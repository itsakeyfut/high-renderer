#pragma once

#include "Core/Types.h"

#include <format>
#include <string>
#include <string_view>

namespace Core {

// ログの詳細度。UE の ELogVerbosity と同じ並びで、上ほど重要。
enum class LogVerbosity : uint8 {
    Fatal, // 出力したあと、プログラムを止める
    Error,
    Warning,
    Display, // 通常の情報
    Log,     // 開発者向けの情報
    Verbose,
    VeryVerbose,
};

// ログのカテゴリ。UE の DECLARE_LOG_CATEGORY に当たる。
// カテゴリごとに、どの詳細度まで出力するかを決められる。
class LogCategory {
  public:
    constexpr LogCategory(std::string_view name, LogVerbosity verbosity)
        : m_Name(name), m_Verbosity(verbosity) {}

    std::string_view GetName() const { return m_Name; }
    LogVerbosity GetVerbosity() const { return m_Verbosity; }
    void SetVerbosity(LogVerbosity verbosity) { m_Verbosity = verbosity; }

    // verbosity の重要度が、カテゴリに設定した詳細度以上なら true
    bool IsEnabled(LogVerbosity verbosity) const { return verbosity <= m_Verbosity; }

  private:
    std::string_view m_Name;
    LogVerbosity m_Verbosity;
};

std::string_view ToString(LogVerbosity verbosity);

// 1 行分のログを組み立てる。例: "[12:34:56.789] LogRHI: Warning: message"
std::string FormatLogLine(std::string_view timestamp, const LogCategory& category,
                          LogVerbosity verbosity, std::string_view message);

// ログを出力する（標準エラー出力と、デバッガーの出力ウィンドウ）。Fatal ならプログラムを止める。
void WriteLog(const LogCategory& category, LogVerbosity verbosity, std::string_view message);

} // namespace Core

// カテゴリの宣言と定義。ヘッダで宣言し、どれか 1 つの .cpp で定義する。
#define HR_DECLARE_LOG_CATEGORY(name) extern ::Core::LogCategory name
#define HR_DEFINE_LOG_CATEGORY(name, verbosity)                                                    \
    ::Core::LogCategory name { #name, ::Core::LogVerbosity::verbosity }
// 1 つの .cpp の中だけで使うカテゴリ
#define HR_DEFINE_LOG_CATEGORY_STATIC(name, verbosity)                                             \
    static ::Core::LogCategory name { #name, ::Core::LogVerbosity::verbosity }

// UE_LOG に当たる。書式は std::format と同じで、書式の誤りにはコンパイル時に検出される。
// 出力しない詳細度のときは、書式の組み立て自体を行わない。
#define HR_LOG(category, verbosity, ...)                                                           \
    do {                                                                                           \
        if ((category).IsEnabled(::Core::LogVerbosity::verbosity)) {                               \
            ::Core::WriteLog((category), ::Core::LogVerbosity::verbosity,                          \
                             std::format(__VA_ARGS__));                                            \
        }                                                                                          \
    } while (false)

// Core 自身が使うカテゴリ
HR_DECLARE_LOG_CATEGORY(LogCore);
