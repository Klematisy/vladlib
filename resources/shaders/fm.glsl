#define PI 3.14159265

// ================= параметры модуляции =================
#define F_CAR  7.0     // частота несущей
#define DEV    3.5     // девиация частоты
#define F_MOD  0.6     // частота меандра (скорость "битов")
#define SPEED  0.40    // прокрутка по времени
#define AMP    0.17    // амплитуда графиков
#define TH     0.006   // толщина линии

vec3 palette(float t) {
    vec3 a = vec3(0.5, 0.5, 0.5);
    vec3 b = vec3(0.5, 0.5, 0.5);
    vec3 c = vec3(1.0, 1.0, 1.0);
    vec3 d = vec3(0.1, 0.4, 0.5);
    return a + b * cos(2.0 * PI * (c * t + d));
}

// --- модулирующий сигнал: меандр +1 / -1 ---
float meander(float t) {
    return sign(0.5 - fract(t * F_MOD));
}

// --- интеграл меандра: треугольник (нужен для фазы!) ---
float meanderInt(float t) {
    float p = fract(t * F_MOD);
    return (p < 0.5 ? p : 1.0 - p) / F_MOD;
}

// --- мгновенная частота и полная фаза ЧМ ---
float instFreq(float t) { return F_CAR + DEV * meander(t); }
float fmPhase (float t) { return 2.0 * PI * (F_CAR * t + DEV * meanderInt(t)); }

// --- расстояние до отрезка (для аккуратных линий) ---
float sdSeg(vec2 p, vec2 a, vec2 b) {
    vec2 pa = p - a, ba = b - a;
    float h = clamp(dot(pa, ba) / dot(ba, ba), 0.0, 1.0);
    return length(pa - ba * h);
}

// --- расстояние до кривой по трём соседним отсчётам ---
float dCurve(vec2 uv, float dx, float vm, float v0, float vp) {
    return min(sdSeg(uv, vec2(uv.x - dx, vm), vec2(uv.x, v0)),
               sdSeg(uv, vec2(uv.x, v0), vec2(uv.x + dx, vp)));
}

vec3 trace(vec2 uv, float dx, float vm, float v0, float vp, vec3 hue) {
    float d = dCurve(uv, dx, vm, v0, vp);
    float line = smoothstep(TH, 0.0, d);        // само тело линии
    float glow = 0.012 / (d + 0.012) * 0.35;    // мягкое свечение
    return hue * (line + glow);
}

void mainImage() {
    vec2 uv = (1.4 * gl_FragCoord.xy - u_Resolution.xy) / u_Resolution.y;
    float aspect = u_Resolution.x / u_Resolution.y;
    float dx = 2.0 / u_Resolution.y;            // шаг = 1 пиксель

    // ось X == время, картинка едет справа налево
    float t = (uv.x + aspect) + u_Time * SPEED;

    vec3 col = vec3(0.02, 0.02, 0.045);

    // фон: подсветка интервалов, где меандр = +1 ("логическая 1")
    float bit = 0.5 + 0.5 * meander(t);
    col += vec3(0.05, 0.09, 0.15) * bit;

    // вертикальные метки в моменты переключения частоты
    float q  = fract(t * F_MOD * 2.0);
    float ds = min(q, 1.0 - q) / (2.0 * F_MOD);
    col += vec3(0.25, 0.28, 0.35) * smoothstep(0.004, 0.0, ds);

    // нулевые оси трёх графиков
    float Y0 = 0.62, Y1 = 0.0, Y2 = -0.62;
    col += vec3(0.10) * smoothstep(0.002, 0.0, abs(uv.y - Y0));
    col += vec3(0.10) * smoothstep(0.002, 0.0, abs(uv.y - Y1));
    col += vec3(0.10) * smoothstep(0.002, 0.0, abs(uv.y - Y2));

    // 1) модулирующий меандр
    col += trace(uv, dx,
        Y0 + AMP * meander(t - dx),
        Y0 + AMP * meander(t),
        Y0 + AMP * meander(t + dx),
        palette(0.15 + 0.1 * bit));

    // 2) немодулированная несущая (для сравнения)
    col += trace(uv, dx,
        Y1 + AMP * sin(2.0 * PI * F_CAR * (t - dx)),
        Y1 + AMP * sin(2.0 * PI * F_CAR * t),
        Y1 + AMP * sin(2.0 * PI * F_CAR * (t + dx)),
        palette(0.55));

    // 3) результат ЧМ — цвет линии зависит от мгновенной частоты
    vec3 hueFM = palette(0.35 + 0.35 * (instFreq(t) - F_CAR) / DEV);
    col += trace(uv, dx,
        Y2 + AMP * sin(fmPhase(t - dx)),
        Y2 + AMP * sin(fmPhase(t)),
        Y2 + AMP * sin(fmPhase(t + dx)),
        hueFM);

    // лёгкая виньетка
    col *= 1.0 - 0.25 * dot(uv, uv) * 0.5;

    o_Color = vec4(col, 1.0);
}