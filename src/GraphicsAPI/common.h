#pragma once

#include <cinttypes>
#include <cstdlib>

#define PUBLIC public:
#define READONLY public:
#define PRIVATE
#define PROTECTED
// #define PRIVATE private:
// #define PROTECTED protected:


using i8  = int8_t;
using i16 = int16_t;
using i32 = int32_t;
using i64 = int64_t;

using u0  = void;
using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

using f32 = float;
using f64 = double;

struct Rectanglei {
    i32 x, y, width, height;
};

struct Rectanglef {
    float x, y, width, height;
};

struct Rectangled {
    double x, y, width, height;
};

class Range {
PUBLIC
    inline Range() = default;

    inline Range(u32 size) {
        data = (u8*)std::calloc(size, 1);
        r_Capacity = size;
    }

    inline Range(const Range& other) = delete;
    inline Range& operator=(const Range& other) = delete;

    inline Range(Range&& other) noexcept {
        if (data) {
            std::free(data);
        }

        data = other.data;
        r_Capacity = other.r_Capacity;
        other.data = nullptr;
        other.r_Capacity = 0;
    }

    inline Range& operator=(Range&& other) noexcept {
        if (data) {
            std::free(data);
        }

        data = other.data;
        r_Capacity = other.r_Capacity;
        other.data = nullptr;
        other.r_Capacity = 0;

        return *this;
    }

    inline ~Range() {
        if (data) std::free(data);
        data = nullptr;
    }

    u8* data = nullptr;
READONLY
    u32 r_Capacity = 0;
};

template<class T>
struct ArrayObject {
    T* data = nullptr;
    u32 size = 0;
};

template<class T>
struct MatrixObject {
    T* data = nullptr;
    u32 w = 0;
    u32 h = 0;
};

template<class T>
class HeapArray {
PUBLIC
    inline HeapArray() = default;

    inline u0 Resize(u32 size) {
        m_Range = Range(sizeof(T) * size);
        r_Size = size;
    }

    inline u0 Reverse(u32 size) {
        m_Range = Range(sizeof(T) * size);
    }

    inline u32 Capacity() const {
        return m_Range.r_Capacity;
    }

    inline u0 PushBack(T element) {
        m_Range.data[sizeof(T) * r_Size++] = element;
    }

    inline u0 Clear() {
        r_Size = 0;
    }

    inline T* data() {
        return (T*)m_Range.data;
    }

    inline const T* data() const {
        return (const T*)m_Range.data;
    }

    inline T& operator[](u32 i) {
        if (r_Size < i) {
            return *(T*)m_Range.data;
        }

        return *(T*)(m_Range.data + sizeof(T) * i);
    }

    inline const T& operator[](u32 i) const {
        if (r_Size < i) {
            return *(T*)m_Range.data;
        }
        return *(T*)(m_Range.data + sizeof(T) * i);
    }
READONLY
    u32 r_Size = 0;
PRIVATE
    Range m_Range;
};

template <class T, class U>
struct isSame {
    static constexpr bool value = false;
};

template <class T>
struct isSame<T, T> {
    static constexpr bool value = true;
};
