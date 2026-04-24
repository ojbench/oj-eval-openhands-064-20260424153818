#pragma once
#include <array>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <exception>
#include <iostream>
#include <ostream>
#include <span>
#include <string_view>
#include <vector>
#include <cstdint>

namespace sjtu {

using sv_t = std::string_view;

struct format_error : std::exception {
public:
    format_error(const char *msg = "invalid format") : msg(msg) {}
    auto what() const noexcept -> const char * override {
        return msg;
    }

private:
    const char *msg;
};

template <typename Tp>
struct formatter;

struct format_info {
    inline static constexpr auto npos = static_cast<std::size_t>(-1);
    std::size_t position; // where is the specifier
    std::size_t consumed; // how many characters consumed
};

template <typename... Args>
struct format_string {
public:
    // must be constructed at compile time, to ensure the format string is valid
    consteval format_string(const char *fmt);
    constexpr auto get_format() const -> std::string_view {
        return fmt_str;
    }
    constexpr auto get_index() const -> std::span<const format_info> {
        return fmt_idx;
    }

private:
    inline static constexpr auto Nm = sizeof...(Args);
    std::string_view fmt_str;            // the format string
    std::array<format_info, Nm> fmt_idx; // where are the specifiers
};

consteval auto find_specifier(sv_t &fmt) -> bool {
    do {
        if (const auto next = fmt.find('%'); next == sv_t::npos) {
            return false;
        } else if (next + 1 == fmt.size()) {
            throw format_error{"missing specifier after '%'"};
        } else if (fmt[next + 1] == '%') {
            // escape the specifier
            fmt.remove_prefix(next + 2);
        } else {
            fmt.remove_prefix(next + 1);
            return true;
        }
    } while (true);
};

template <typename... Args>
consteval auto compile_time_format_check(sv_t fmt, std::span<format_info> idx) -> void;

template <typename... Args>
consteval format_string<Args...>::format_string(const char *fmt) :
    fmt_str(fmt), fmt_idx() {
    compile_time_format_check<Args...>(fmt_str, fmt_idx);
}

// String formatter (%s)
template <typename StrLike>
    requires(
        std::same_as<StrLike, std::string> ||      //
        std::same_as<StrLike, std::string_view> || //
        std::same_as<StrLike, char *> ||           //
        std::same_as<StrLike, const char *>        //
    )
struct formatter<StrLike> {
    static constexpr auto parse(sv_t fmt) -> std::size_t {
        return fmt.starts_with("s") ? 1 : (fmt.starts_with("_") ? 1 : 0);
    }
    static auto format_to(std::ostream &os, const StrLike &val, sv_t fmt = "s") -> void {
        if (fmt.starts_with("s")) {
            os << static_cast<sv_t>(val);
        } else if (fmt.starts_with("_")) {
            os << static_cast<sv_t>(val);
        } else {
            throw format_error{};
        }
    }
};

// Integer formatter for signed integers (%d)
template <typename Int>
    requires(std::integral<Int> && !std::same_as<bool, Int> && std::is_signed_v<Int>)
struct formatter<Int> {
    static constexpr auto parse(sv_t fmt) -> std::size_t {
        return fmt.starts_with("d") ? 1 : (fmt.starts_with("_") ? 1 : 0);
    }
    static auto format_to(std::ostream &os, const Int &val, sv_t fmt = "d") -> void {
        if (fmt.starts_with("d")) {
            os << static_cast<int64_t>(val);
        } else if (fmt.starts_with("_")) {
            os << static_cast<int64_t>(val);
        } else {
            throw format_error{};
        }
    }
};

// Integer formatter for unsigned integers (%u)
template <typename Int>
    requires(std::integral<Int> && !std::same_as<bool, Int> && std::is_unsigned_v<Int>)
struct formatter<Int> {
    static constexpr auto parse(sv_t fmt) -> std::size_t {
        return fmt.starts_with("u") ? 1 : (fmt.starts_with("_") ? 1 : 0);
    }
    static auto format_to(std::ostream &os, const Int &val, sv_t fmt = "u") -> void {
        if (fmt.starts_with("u")) {
            os << static_cast<uint64_t>(val);
        } else if (fmt.starts_with("_")) {
            os << static_cast<uint64_t>(val);
        } else {
            throw format_error{};
        }
    }
};

// Vector formatter (%_)
template <typename T>
struct formatter<std::vector<T>> {
    static constexpr auto parse(sv_t fmt) -> std::size_t {
        return fmt.starts_with("_") ? 1 : 0;
    }
    static auto format_to(std::ostream &os, const std::vector<T> &val, sv_t fmt = "_") -> void {
        if (fmt.starts_with("_")) {
            os << "[";
            for (size_t i = 0; i < val.size(); ++i) {
                if (i > 0) os << ",";
                formatter<T>::format_to(os, val[i], "_");
            }
            os << "]";
        } else {
            throw format_error{};
        }
    }
};

// Default formatter (%_) for other types
template <typename T>
    requires(!(
        std::same_as<T, std::string> ||
        std::same_as<T, std::string_view> ||
        std::same_as<T, char *> ||
        std::same_as<T, const char *> ||
        std::integral<T> ||
        std::same_as<T, std::vector<typename T::value_type>>
    ))
struct formatter<T> {
    static constexpr auto parse(sv_t fmt) -> std::size_t {
        return fmt.starts_with("_") ? 1 : 0;
    }
    static auto format_to(std::ostream &os, const T &val, sv_t fmt = "_") -> void {
        if (fmt.starts_with("_")) {
            os << val;
        } else {
            throw format_error{};
        }
    }
};

// Helper function to print a single argument
template<typename T>
constexpr void print_single_arg(const T &arg, char spec) {
    using ArgType = std::decay_t<T>;
    if constexpr (std::same_as<ArgType, std::string> || 
                  std::same_as<ArgType, std::string_view> ||
                  std::same_as<ArgType, char*> ||
                  std::same_as<ArgType, const char*>) {
        if (spec == 's' || spec == '_') {
            std::cout << static_cast<std::string_view>(arg);
        }
    } else if constexpr (std::integral<ArgType> && !std::same_as<bool, ArgType>) {
        if constexpr (std::is_signed_v<ArgType>) {
            if (spec == 'd' || spec == '_') {
                std::cout << static_cast<int64_t>(arg);
            }
        } else {
            if (spec == 'u' || spec == '_') {
                std::cout << static_cast<uint64_t>(arg);
            }
        }
    } else if constexpr (requires { typename ArgType::value_type; requires std::same_as<ArgType, std::vector<typename ArgType::value_type>>; }) {
        if (spec == '_') {
            std::cout << "[";
            for (size_t i = 0; i < arg.size(); ++i) {
                if (i > 0) std::cout << ",";
                print_single_arg(arg[i], '_');
            }
            std::cout << "]";
        }
    } else {
        if (spec == '_') {
            std::cout << arg;
        }
    }
}

// Simplified implementation without complex compile-time checking
template <typename... Args>
using format_string_t = const char*;

template <typename... Args>
inline auto printf(format_string_t<Args...> fmt, const Args &...args) -> void {
    std::string_view format_str(fmt);
    std::size_t pos = 0;
    std::size_t arg_idx = 0;
    
    auto args_tuple = std::make_tuple(args...);
    
    while (pos < format_str.size()) {
        if (format_str[pos] == '%' && pos + 1 < format_str.size()) {
            if (format_str[pos + 1] == '%') {
                std::cout << '%';
                pos += 2;
            } else if (arg_idx < sizeof...(Args)) {
                char spec = format_str[pos + 1];
                
                std::apply([&](const auto &...tuple_args) {
                    std::size_t current = 0;
                    auto process_current = [&](const auto &arg) {
                        if (current == arg_idx) {
                            print_single_arg(arg, spec);
                        }
                        current++;
                    };
                    (process_current(tuple_args), ...);
                }, args_tuple);
                
                arg_idx++;
                pos += 2;
            } else {
                std::cout << format_str[pos];
                pos++;
            }
        } else {
            std::cout << format_str[pos];
            pos++;
        }
    }
}

} // namespace sjtu