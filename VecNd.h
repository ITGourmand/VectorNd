#pragma once
#include <array>
#include <cmath>
#include <string>
#include <iostream>
#include <algorithm>
#include <type_traits>
#include <cstdint>

#if __has_include(<bx/math.h>)
    #include <bx/math.h>
    #define GD_VEC_USE_BX
#endif

namespace gd {
    template<size_t N, typename T>
    struct vectornd {
        static_assert(std::is_arithmetic<T>::value, "must be numeric");
        std::array<T, N> v{};

        constexpr vectornd() = default;
        template<typename... A, typename = std::enable_if_t<sizeof...(A) == N>>
        constexpr vectornd(A... a) : v{static_cast<T>(a)...} {}
        explicit constexpr vectornd(T s) { v.fill(s); }

        constexpr static vectornd forward()    { vectornd r; if constexpr(N>=3) r.z() =  1; return r; }
        constexpr static vectornd back()  { vectornd r; if constexpr(N>=3) r.z() = -1; return r; }
        constexpr static vectornd up()    { vectornd r; if constexpr(N>=2) r.y() =  1; return r; }
        constexpr static vectornd down()  { vectornd r; if constexpr(N>=2) r.y() = -1; return r; }
        constexpr static vectornd right() { vectornd r; if constexpr(N>=1) r.x() =  1; return r; }
        constexpr static vectornd left()  { vectornd r; if constexpr(N>=1) r.x() = -1; return r; }

        constexpr T& x() { return v[0]; } constexpr const T& x() const { return v[0]; }
        constexpr T& y() { return v[1]; } constexpr const T& y() const { return v[1]; }
        constexpr T& z() { return v[2]; } constexpr const T& z() const { return v[2]; }
        constexpr T& w() { static_assert(N>3); return v[3]; } constexpr const T& w() const { static_assert(N>3); return v[3]; }
        
        operator T*() { return v.data(); }
        operator const T*() const { return v.data(); }
        constexpr std::array<T, N> a() const { return v; }
        constexpr T mag2() const { T s=0; for(auto x:v) s+=x*x; return s; }
        auto mag() const { return std::sqrt(mag2()); }
        vectornd norm() const { auto m=mag(); return m==0 ? vectornd(0) : *this/m; }
        
        constexpr T dot(const vectornd& r) const { T s=0; for(size_t i=0; i<N; ++i) s+=v[i]*r.v[i]; return s; }
        constexpr auto cross(const vectornd& r) const {
            if constexpr (N==2) return v[0]*r.v[1] - v[1]*r.v[0];
            else if constexpr (N==3) return vectornd(v[1]*r.v[2]-v[2]*r.v[1], v[2]*r.v[0]-v[0]*r.v[2], v[0]*r.v[1]-v[1]*r.v[0]);
            else return T(0);
        }

        constexpr vectornd floor() const { vectornd r; for(size_t i=0;i<N;++i) r[i]=std::floor(v[i]); return r; }
        constexpr vectornd ceil() const { vectornd r; for(size_t i=0;i<N;++i) r[i]=std::ceil(v[i]); return r; }
        constexpr vectornd max(const vectornd& o) const { vectornd r; for(size_t i=0;i<N;++i) r[i]=std::max(v[i],o.v[i]); return r; }
        constexpr vectornd min(const vectornd& o) const { vectornd r; for(size_t i=0;i<N;++i) r[i]=std::min(v[i],o.v[i]); return r; }
        constexpr vectornd clamp(const vectornd& mn, const vectornd& mx) const { return max(mn).min(mx); }
        constexpr vectornd lerp(const vectornd& o, double t) const { return *this * T(1.0-t) + o * T(t); }
        constexpr vectornd reflect(const vectornd& n) const { return *this - n * (2.0*dot(n)); }
        
        std::string str() const { std::string s="("; for(size_t i=0;i<N;++i) s+=(i?", ":"")+std::to_string(v[i]); return s+")"; }
        
        template<size_t M, typename F> 
        constexpr operator vectornd<M, F>() const { 
            vectornd<M, F> r;
            constexpr size_t limit = (N < M) ? N : M;
            
            for(size_t i = 0; i < limit; ++i) {
                r[i] = static_cast<F>(v[i]); 
            }
            return r; 
        }
        
        T& operator[](size_t i) { return v[i]; } const T& operator[](size_t i) const { return v[i]; }
        auto begin() { return v.begin(); } auto end() { return v.end(); }
        auto begin() const { return v.begin(); } auto end() const { return v.end(); }
        constexpr bool operator==(const vectornd& r) const { return v==r.v; }
        constexpr bool operator!=(const vectornd& r) const { return v!=r.v; }


        #ifdef GD_VEC_USE_BX
        private:
            template<typename F, typename... Args>
            vectornd _apply(F func, Args&&... args) const {
                float m[16]; func(m, std::forward<Args>(args)...);
                vectornd r = *this;
                float ti[4] = { (float)v[0], N>1?(float)v[1]:0.f, N>2?(float)v[2]:0.f, 1.0f };
                float to[4];
                bx::vec4MulMtx(to, ti, m);
                r.v[0]=(T)to[0];
                if constexpr(N>1) r.v[1]=(T)to[1];
                if constexpr(N>2) r.v[2]=(T)to[2];
                return r;
            }
        public:
            vectornd rotX(float a) const { return _apply(bx::mtxRotateX, a); }
            vectornd rotY(float a) const { return _apply(bx::mtxRotateY, a); }
            vectornd rotZ(float a) const { return _apply(bx::mtxRotateZ, a); }
            vectornd rotXYZ(float x, float y, float z) const { return _apply(bx::mtxRotateXYZ, x, y, z); }
            vectornd rotZYX(float x, float y, float z) const { return _apply(bx::mtxRotateZYX, x, y, z); }
            
            vectornd rotXY(float x, float y) const { return rotXYZ(x, y, 0); }
            vectornd rotXZ(float x, float z) const { return rotXYZ(x, 0, z); }
            vectornd rotYZ(float y, float z) const { return rotXYZ(0, y, z); }
            vectornd rotYX(float y, float x) const { return rotZYX(x, y, 0); }
            vectornd rotZX(float z, float x) const { return rotZYX(x, 0, z); }
            vectornd rotZY(float z, float y) const { return rotZYX(0, y, z); }
        #endif

    };
    
    #pragma region << Operator
    template<size_t N, typename T, typename U> 
    constexpr auto operator<<(const vectornd<N,T>& l, const vectornd<N,U>& r) { 
        static_assert(std::is_integral_v<T> && std::is_integral_v<U>, "Bit shifting requires integral types");
        vectornd<N,decltype(l.v[0] << r.v[0])> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i] << r.v[i]; 
        return res; 
    }
    
    template<size_t N, typename T, typename S> 
    constexpr auto operator<<(const vectornd<N,T>& l, S s) { 
        static_assert(std::is_integral_v<T> && std::is_integral_v<S>, "Bit shifting requires integral types");
        vectornd<N,decltype(l.v[0] << s)> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i] << s; 
        return res; 
    }

    template<size_t N, typename T, typename S, typename = std::enable_if_t<std::is_integral_v<S>>>
    constexpr auto operator<<(S s, const vectornd<N,T>& r) { 
        static_assert(std::is_integral_v<T>, "Bit shifting requires integral types");
        vectornd<N,decltype(s << r.v[0])> res; 
        for(size_t i=0;i<N;++i) res[i] = s << r.v[i]; 
        return res; 
    }

    #pragma endregion

    #pragma region >> Operator

    template<size_t N, typename T, typename U> 
    constexpr auto operator>>(const vectornd<N,T>& l, const vectornd<N,U>& r) { 
        static_assert(std::is_integral_v<T> && std::is_integral_v<U>, "Bit shifting requires integral types");
        vectornd<N,decltype(l.v[0] >> r.v[0])> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i] >> r.v[i]; 
        return res; 
    }

    template<size_t N, typename T, typename S> 
    constexpr auto operator>>(const vectornd<N,T>& l, S s) { 
        static_assert(std::is_integral_v<T> && std::is_integral_v<S>, "Bit shifting requires integral types");
        vectornd<N,decltype(l.v[0] >> s)> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i] >> s; 
        return res; 
    }

    template<size_t N, typename T, typename S, typename = std::enable_if_t<std::is_integral_v<S>>>
    constexpr auto operator>>(S s, const vectornd<N,T>& r) { 
        static_assert(std::is_integral_v<T>, "Bit shifting requires integral types");
        vectornd<N,decltype(s >> r.v[0])> res; 
        for(size_t i=0;i<N;++i) res[i] = s >> r.v[i]; 
        return res; 
    }

    #pragma endregion

    #pragma region % Operator
    namespace detail {
        template<typename T, typename U>
        constexpr auto smart_mod(T l, U r) {
            if constexpr (std::is_floating_point_v<T> || std::is_floating_point_v<U>) {
                return std::fmod(l, r);
            } else {
                return l % r;
            }
        }
    }

    template<size_t N, typename T, typename U> 
    constexpr auto operator%(const vectornd<N,T>& l, const vectornd<N,U>& r) { 
        vectornd<N,decltype(detail::smart_mod(l.v[0], r.v[0]))> res; 
        for(size_t i=0;i<N;++i) res[i] = detail::smart_mod(l.v[i], r.v[i]); 
        return res; 
    }

    template<size_t N, typename T, typename S> 
    constexpr auto operator%(const vectornd<N,T>& l, S s) { 
        vectornd<N,decltype(detail::smart_mod(l.v[0], s))> res; 
        for(size_t i=0;i<N;++i) res[i] = detail::smart_mod(l.v[i], s); 
        return res; 
    }

    template<size_t N, typename T, typename S, typename = std::enable_if_t<std::is_arithmetic_v<S>>>
    constexpr auto operator%(S s, const vectornd<N,T>& r) { 
        vectornd<N,decltype(detail::smart_mod(s, r.v[0]))> res; 
        for(size_t i=0;i<N;++i) res[i] = detail::smart_mod(s, r.v[i]); 
        return res; 
    }

    #pragma endregion

    #pragma region & Operator
    template<size_t N, typename T, typename U> 
    constexpr auto operator&(const vectornd<N,T>& l, const vectornd<N,U>& r) { 
        static_assert(std::is_integral_v<T> && std::is_integral_v<U>, "Bitwise AND requires integral types");
        vectornd<N,decltype(l.v[0] & r.v[0])> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i] & r.v[i]; 
        return res; 
    }

    template<size_t N, typename T, typename S> 
    constexpr auto operator&(const vectornd<N,T>& l, S s) { 
        static_assert(std::is_integral_v<T> && std::is_integral_v<S>, "Bitwise requires integral types");
        vectornd<N,decltype(l.v[0] & s)> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i] & s; 
        return res; 
    }

    template<size_t N, typename T, typename S, typename = std::enable_if_t<std::is_integral_v<S>>>
    constexpr auto operator&(S s, const vectornd<N,T>& r) { 
        static_assert(std::is_integral_v<T>, "Bitwise requires integral types");
        return r & s;
    }

    #pragma endregion

    #pragma region | Operator
    template<size_t N, typename T, typename U> 
    constexpr auto operator|(const vectornd<N,T>& l, const vectornd<N,U>& r) { 
        static_assert(std::is_integral_v<T> && std::is_integral_v<U>, "Bitwise OR requires integral types");
        vectornd<N,decltype(l.v[0] | r.v[0])> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i] | r.v[i]; 
        return res; 
    }

    template<size_t N, typename T, typename S> 
    constexpr auto operator|(const vectornd<N,T>& l, S s) { 
        static_assert(std::is_integral_v<T> && std::is_integral_v<S>, "Bitwise requires integral types");
        vectornd<N,decltype(l.v[0] | s)> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i] | s; 
        return res; 
    }

    template<size_t N, typename T, typename S, typename = std::enable_if_t<std::is_integral_v<S>>>
    constexpr auto operator|(S s, const vectornd<N,T>& r) { 
        static_assert(std::is_integral_v<T>, "Bitwise requires integral types");
        return r | s; 
    }

    #pragma endregion

    #pragma region ^ Operator
    template<size_t N, typename T, typename U> 
    constexpr auto operator^(const vectornd<N,T>& l, const vectornd<N,U>& r) { 
        static_assert(std::is_integral_v<T> && std::is_integral_v<U>, "Bitwise XOR requires integral types");
        vectornd<N,decltype(l.v[0] ^ r.v[0])> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i] ^ r.v[i]; 
        return res; 
    }

    template<size_t N, typename T, typename S, typename = std::enable_if_t<std::is_integral_v<S>>>
    constexpr auto operator^(S s, const vectornd<N,T>& r) { 
        static_assert(std::is_integral_v<T>, "Bitwise requires integral types");
        return r ^ s; 
    }


    template<size_t N, typename T, typename S> 
    constexpr auto operator^(const vectornd<N,T>& l, S s) { 
        static_assert(std::is_integral_v<T> && std::is_integral_v<S>, "Bitwise requires integral types");
        vectornd<N,decltype(l.v[0] ^ s)> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i] ^ s; 
        return res; 
    }
    #pragma endregion


    #pragma region Self Operator
    
    template<size_t N, typename T, typename U> constexpr auto& operator<<=(vectornd<N,T>& l, const U& r) { l = l << r; return l; }
    template<size_t N, typename T, typename U> constexpr auto& operator>>=(vectornd<N,T>& l, const U& r) { l = l >> r; return l; }
    template<size_t N, typename T, typename U> constexpr auto& operator%=(vectornd<N,T>& l, const U& r) { l = l % r; return l; }
    template<size_t N, typename T, typename U> constexpr auto& operator&=(vectornd<N,T>& l, const U& r) { l = l & r; return l; }
    template<size_t N, typename T, typename U> constexpr auto& operator|=(vectornd<N,T>& l, const U& r) { l = l | r; return l; }
    template<size_t N, typename T, typename U> constexpr auto& operator^=(vectornd<N,T>& l, const U& r) { l = l ^ r; return l; }

    
    template<size_t N, typename T, typename U> constexpr auto& operator+=(vectornd<N,T>& l, const U& r) { l=l+r; return l; }
    template<size_t N, typename T, typename U> constexpr auto& operator-=(vectornd<N,T>& l, const U& r) { l=l-r; return l; }
    template<size_t N, typename T, typename U> constexpr auto& operator*=(vectornd<N,T>& l, const U& r) { l=l*r; return l; }
    template<size_t N, typename T, typename U> constexpr auto& operator/=(vectornd<N,T>& l, const U& r) { l=l/r; return l; }

    #pragma endregion

    #pragma region Unary Operator
	template<size_t N, typename T> constexpr auto operator+(const vectornd<N,T>& v) { return v; }
    template<size_t N, typename T> constexpr auto operator-(const vectornd<N,T>& v) { return v*T(-1); }
    template<size_t N, typename T> std::ostream& operator<<(std::ostream& os, const vectornd<N,T>& v) { return os << v.str(); }
    template<size_t N, typename T> 
    constexpr auto operator~(const vectornd<N,T>& v) { 
        static_assert(std::is_integral_v<T>, "Bitwise NOT requires integral types");
        vectornd<N,T> res; 
        for(size_t i=0;i<N;++i) res[i] = ~v.v[i]; 
        return res; 
    }

    #pragma endregion

    #pragma region + Operator

    template<size_t N, typename T, typename U> 
    constexpr auto operator+(const vectornd<N,T>& l, const vectornd<N,U>& r) { 
        vectornd<N,decltype(l.v[0]+r.v[0])> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i]+r.v[i]; 
        return res; 
    }

    template<size_t N, typename T, typename S, typename = std::enable_if_t<std::is_arithmetic_v<S>>>
    constexpr auto operator+(const vectornd<N,T>& l, S s) { 
        vectornd<N,decltype(l.v[0]+s)> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i]+s; 
        return res; 
    }
    
    template<size_t N, typename T, typename S, typename = std::enable_if_t<std::is_arithmetic_v<S>>>
    constexpr auto operator+(S s, const vectornd<N,T>& r) { 
        return r + s;
    }
    
    #pragma endregion
    
    #pragma region - Operator

    template<size_t N, typename T, typename U> 
    constexpr auto operator-(const vectornd<N,T>& l, const vectornd<N,U>& r) { 
        vectornd<N,decltype(l.v[0]-r.v[0])> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i]-r.v[i]; 
        return res; 
    }

    template<size_t N, typename T, typename S, typename = std::enable_if_t<std::is_arithmetic_v<S>>>
    constexpr auto operator-(const vectornd<N,T>& l, S s) { 
        vectornd<N,decltype(l.v[0]-s)> res; 
        for(size_t i=0;i<N;++i) res[i]=l.v[i]-s; 
        return res; 
    }

    template<size_t N, typename T, typename S, typename = std::enable_if_t<std::is_arithmetic_v<S>>>
    constexpr auto operator-(S s, const vectornd<N,T>& r) { 
        vectornd<N,decltype(s-r[0])> res; 
        for(size_t i=0;i<N;++i) res[i]=s-r[i]; 
        return res; 
    }

    #pragma endregion

    #pragma region * Operator
   
    template<size_t N, typename T, typename U> 
    constexpr auto operator*(const vectornd<N,T>& l, const vectornd<N,U>& r) { 
        vectornd<N, decltype(l.v[0] * r.v[0])> res; 
        for(size_t i = 0; i < N; ++i) {
            res[i] = l.v[i] * r.v[i];
        }
        return res; 
    }

    template<size_t N, typename T, typename S> 
    constexpr auto operator*(const vectornd<N,T>& l, S s) { 
        vectornd<N, decltype(l.v[0] * s)> res; 
        for(size_t i = 0; i < N; ++i) {
            res[i] = l.v[i] * s;
        }
        return res; 
    }

    template<size_t N, typename T, typename S> 
    constexpr auto operator*(S s, const vectornd<N,T>& r) { 
        return r * s; 
    }
    #pragma endregion

    #pragma region / Operator
    template<size_t N, typename T, typename U> 
    constexpr auto operator/(const vectornd<N,T>& l, const vectornd<N,U>& r) { 
        vectornd<N, decltype(l.v[0] / r.v[0])> res; 
        for(size_t i = 0; i < N; ++i) {
            res[i] = l.v[i] / r.v[i];
        }
        return res; 
    }
    
    template<size_t N, typename T, typename S> 
    constexpr auto operator/(const vectornd<N,T>& l, S s) { 
        vectornd<N, decltype(l.v[0] / s)> res; 
        for(size_t i = 0; i < N; ++i) {
            res[i] = l.v[i] / s;
        }
        return res; 
    }

    template<size_t N, typename T, typename S, typename = std::enable_if_t<std::is_arithmetic_v<S>>>
    constexpr auto operator/(S s, const vectornd<N,T>& r) { 
        vectornd<N, decltype(s / r.v[0])> res; 
        for(size_t i = 0; i < N; ++i) {
            res[i] = s / r.v[i];
        }
        return res; 
    }
    #pragma endregion

    #pragma region Comparator
	template<size_t N, typename T, typename U>
    constexpr bool operator==(const vectornd<N,T>& l, const vectornd<N,U>& r) {
        for(size_t i=0; i<N; ++i) if(l[i] != r[i]) return false;
        return true;
    }
    template<size_t N, typename T, typename U>
    constexpr bool operator!=(const vectornd<N,T>& l, const vectornd<N,U>& r) { return !(l == r); }


	template<size_t N, typename T, typename U>
	constexpr bool operator<(const vectornd<N,T>& l, const vectornd<N,U>& r) {
		for (size_t i = N; i-- > 0; ) { // Last dimension is most significant for ordering
			if(l[i] < r[i]) return true;
			if(l[i] > r[i]) return false;
		}
		return false;
	}
	template<size_t N, typename T, typename U> constexpr bool operator>(const vectornd<N,T>& l, const vectornd<N,U>& r) { return r < l; }
	template<size_t N, typename T, typename U> constexpr bool operator<=(const vectornd<N,T>& l, const vectornd<N,U>& r) { return !(r < l); }
	template<size_t N, typename T, typename U> constexpr bool operator>=(const vectornd<N,T>& l, const vectornd<N,U>& r) { return !(l < r); }

    #pragma endregion




    template<typename T> using vector1d = vectornd<1, T>;
    template<typename T> using vector2d = vectornd<2, T>;
    template<typename T> using vector3d = vectornd<3, T>;
    using vi1d = vector1d<int32_t>; using vu1d = vector1d<uint32_t>; using vf1d = vector1d<float>; using vd1d = vector1d<double>;
    using vi2d = vector2d<int32_t>; using vu2d = vector2d<uint32_t>; using vf2d = vector2d<float>; using vd2d = vector2d<double>;
    using vi3d = vector3d<int32_t>; using vu3d = vector3d<uint32_t>; using vf3d = vector3d<float>; using vd3d = vector3d<double>;
}