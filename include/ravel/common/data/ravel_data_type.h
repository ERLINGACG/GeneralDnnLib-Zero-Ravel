//
// Created by HP on 2026/12/23.
//

#ifndef RAVEL_DATA_TYPE_H
#define RAVEL_DATA_TYPE_H
#include <cstdint>
#include <string>
#include <variant>

namespace ravel::data {

    struct RavelFp32 {
        static constexpr size_t   length = sizeof(float);
        static constexpr char     type[] = "kFp32";
    };

    struct RavelFp16 {
        static constexpr size_t   length = sizeof(uint16_t);
        static constexpr char     type[] = "kFp16";
    };

    struct RavelInt64{
        static constexpr size_t   length = sizeof(int64_t);
        static constexpr char     type[] = "kInt64";
    };

    struct RavelInt32 {
        static constexpr size_t   length = sizeof(int32_t);
        static constexpr char     type[] = "kInt32";
    };

    struct RavelInt8 {
        static constexpr size_t   length = sizeof(int8_t);
        static constexpr char     type[] = "kInt8";
    };

    struct RavelNone {
        static constexpr size_t   length = 0;
        static constexpr char     type[] = "kNone";
    };

    using RavelDataType = std::variant<
        RavelFp32,
        RavelFp16,
        RavelInt64,
        RavelInt32,
        RavelInt8,
        RavelNone
    >;

}
namespace ravel::data { //TODO: 添加输入输出类型

    struct RavelInput{
        static constexpr char     type[] = "kInput";
    };
    struct RavelOutput{
        static constexpr char     type[] = "kOutput";
    };

    struct RavelIONone{
        static constexpr char     type[] = "kNone";
    };

    using RavelIO = std::variant<RavelInput, RavelOutput, RavelIONone>;
}

namespace ravel::data {

    template <typename V> struct TypeChecker;
    template <typename... Ts>
    struct TypeChecker<std::variant<Ts...>> {
        // fold：对所有 Ts 的 type 依次做 ==，任意一个命中即 true
        static bool check(const std::string& s) {
            return ((s == Ts::type) || ...);
        }
    };

    inline bool check(const std::string& type) {
        return TypeChecker<RavelDataType>::check(type);
    }

    inline size_t length(const RavelDataType& dt) {
        return std::visit([](const auto& t) { return t.length; }, dt);
    }

    inline std::string to_string(const RavelDataType& dt){
        return std::visit([](const auto& t) { return t.type; }, dt);
    }

}

namespace ravel::data {

      inline std::string to_string(const RavelIO& io){
        return std::visit([](const auto& t) { return t.type; }, io);
      }

      inline bool check_io (const std::string& type) {
          return TypeChecker<RavelIO>::check(type);
      }

}

namespace ravel::data {

    constexpr std::string_view ravelFp32  = RavelFp32::type;
    constexpr std::string_view ravelFp16  = RavelFp16::type;
    constexpr std::string_view ravelInt64 = RavelInt64::type;
    constexpr std::string_view ravelInt32 = RavelInt32::type;
    constexpr std::string_view ravelInt8  = RavelInt8::type;
    constexpr std::string_view ravelNone  = RavelNone::type;
}

namespace ravel::data {
    constexpr std::string_view ravelInput  = RavelInput::type;
    constexpr std::string_view ravelOutput = RavelOutput::type;
    constexpr std::string_view ravelIONone = RavelIONone::type;
}
#endif //RAVEL_DATA_TYPE_H
