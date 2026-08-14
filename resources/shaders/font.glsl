
#include "template.glsl"

#if defined(__VERTEX_SHADER_TYPE__)

void main() {
    transfer_variables_to_fs();
    gl_Position = u_MVP * l_Position;
}

#elif defined(__FRAGMENT_SHADER_TYPE__)

precision mediump float;

in vec2 vUV;
out vec4 fragColor;

float median(float r, float g, float b) {
    return max(min(r, g), min(max(r, g), b));
}

void main() {
    const uint PX_RANGE = 4;
    vec3 msd = texture(u_Texture, v_TexCoords).rgb;
    float sd = median(msd.r, msd.g, msd.b) - 0.5;

    // перевод расстояния из текстурных единиц в пиксели экрана
    float screenPxDist = sd * PX_RANGE / length(fwidth(v_TexCoords.xy) * vec2(textureSize(u_Texture, 0)));

    float alpha = clamp(screenPxDist + 0.5, 0.0, 1.0);
    if (alpha < 0.001) discard;

    fragColor = vec4(v_Color.rgb, v_Color.a * alpha);
}

#endif
