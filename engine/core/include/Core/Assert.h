#pragma once

#include <format>
#include <string_view>

// UE の check / verify / ensure に当たるアサート。
//
// - HR_CHECK(expr) / HR_CHECKF(expr, 書式, ...)
//     「起こるはずがない」ことを確かめる。失敗したら Fatal のログを出して止まる。
//     Shipping（HR_DO_CHECK が 0）では式ごと消えるので、式に副作用を書かない。
// - HR_VERIFY(expr)
//     式は常に評価する。HR_DO_CHECK が 1 なら HR_CHECK と同じく確かめる。
//     戻り値を確かめたい関数呼び出しを包むときに使う。
// - HR_ENSURE(expr)
//     「起きたらバグだが、止めずに続けられる」ことに使う。式は常に評価し、その値を返す。
//     失敗したら Error のログを出す（同じ呼び出し箇所からは 1 回だけ）。

namespace Core::Detail {

[[noreturn]] void CheckFailed(std::string_view expression, std::string_view message,
                              const char* file, int line);
void EnsureFailed(std::string_view expression, const char* file, int line);

} // namespace Core::Detail

#ifndef HR_DO_CHECK
#define HR_CHECK(expr)                                                                             \
    do {                                                                                           \
        if (!(expr)) [[unlikely]] {                                                                \
            ::Core::Detail::CheckFailed(#expr, {}, __FILE__, __LINE__);                            \
        }                                                                                          \
    } while (false)
// 失敗したときのメッセージを std::format の書式で添える
#define HR_CHECKF(expr, ...)                                                                       \
    do {                                                                                           \
        if (!(expr)) [[unlikely]] {                                                                \
            ::Core::Detail::CheckFailed(#expr, std::format(__VA_ARGS__), __FILE__, __LINE__);      \
        }                                                                                          \
    } while (false)
#define HR_VERIFY(expr) HR_CHECK(expr)
#else
#define HR_CHECK(expr) ((void)0)
#define HR_CHECKF(expr, ...) ((void)0)
#define HR_VERIFY(expr) ((void)(expr))
#endif

// 呼び出し箇所ごとに static な「報告済み」フラグを持たせるため、ラムダを即時に呼ぶ
#define HR_ENSURE(expr)                                                                            \
    ((expr) || [](const char* file, int line) {                                                    \
        static bool s_Reported = false;                                                            \
        if (!s_Reported) {                                                                         \
            s_Reported = true;                                                                     \
            ::Core::Detail::EnsureFailed(#expr, file, line);                                       \
        }                                                                                          \
        return false;                                                                              \
    }(__FILE__, __LINE__))
