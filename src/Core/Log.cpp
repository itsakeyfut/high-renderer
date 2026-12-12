#include "Core/Log.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <mutex>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

HR_DEFINE_LOG_CATEGORY(LogCore, Log);

namespace Core {

namespace {

// 複数のスレッドから書いても、行が混ざらないようにする
std::mutex g_LogMutex;

std::string CurrentTimestamp() {
    const auto now = std::chrono::current_zone()->to_local(std::chrono::system_clock::now());
    // 秒の小数部はミリ秒まで
    return std::format("{:%H:%M:%S}", std::chrono::floor<std::chrono::milliseconds>(now));
}

} // namespace

std::string_view ToString(LogVerbosity verbosity) {
    switch (verbosity) {
        case LogVerbosity::Fatal:
            return "Fatal";
        case LogVerbosity::Error:
            return "Error";
        case LogVerbosity::Warning:
            return "Warning";
        case LogVerbosity::Display:
            return "Display";
        case LogVerbosity::Log:
            return "Log";
        case LogVerbosity::Verbose:
            return "Verbose";
        case LogVerbosity::VeryVerbose:
            return "VeryVerbose";
    }
    return "Unknown";
}

std::string FormatLogLine(std::string_view timestamp, const LogCategory& category, LogVerbosity verbosity, std::string_view message) {
    // UE と同じく、Log の詳細度では "Log:" を省く
    if (verbosity == LogVerbosity::Log) {
        return std::format("[{}] {}: {}", timestamp, category.GetName(), message);
    }
    return std::format("[{}] {}: {}: {}", timestamp, category.GetName(), ToString(verbosity), message);
}

void WriteLog(const LogCategory& category, LogVerbosity verbosity, std::string_view message) {
    const std::string line = FormatLogLine(CurrentTimestamp(), category, verbosity, message);
    {
        std::scoped_lock lock(g_LogMutex);
        std::fputs(line.c_str(), stderr);
        std::fputc('\n', stderr);
        // Visual Studio の出力ウィンドウにも出す
        OutputDebugStringA((line + '\n').c_str());
    }

    if (verbosity == LogVerbosity::Fatal) {
        if (IsDebuggerPresent()) {
            __debugbreak();
        }
    }
}

} // namespace Core

#ifdef CUNO_TEST
#include <cuno/test.hpp>

static cuno::test::suite tests = [] {
    using namespace cuno::test;
    using Core::LogCategory;
    using Core::LogVerbosity;

    test("category enables verbosities up to its own", [] {
        const LogCategory category{"LogTest", LogVerbosity::Display};
        expect(category.IsEnabled(LogVerbosity::Error));
        expect(category.IsEnabled(LogVerbosity::Display));
        expect(!category.IsEnabled(LogVerbosity::Log));
        expect(!category.IsEnabled(LogVerbosity::VeryVerbose));
    });

    test("category verbosity can be changed at runtime", [] {
        LogCategory category{"LogTest", LogVerbosity::Warning};
        category.SetVerbosity(LogVerbosity::Verbose);
        expect(category.IsEnabled(LogVerbosity::Verbose));
        expect(!category.IsEnabled(LogVerbosity::VeryVerbose));
    });

    test("log line has timestamp, category and verbosity", [] {
        const LogCategory category{"LogRHI", LogVerbosity::Log};
        expect(eq(Core::FormatLogLine("12:34:56.789", category, LogVerbosity::Warning, "lost"),
                  std::string("[12:34:56.789] LogRHI: Warning: lost")));
    });

    test("log line omits the Log verbosity", [] {
        const LogCategory category{"LogRHI", LogVerbosity::Log};
        expect(eq(Core::FormatLogLine("00:00:00.000", category, LogVerbosity::Log, "hello"),
                  std::string("[00:00:00.000] LogRHI: hello")));
    });

    test("HR_LOG does not format a disabled message", [] {
        LogCategory category{"LogTest", LogVerbosity::Warning};
        int formatted = 0;
        auto countFormat = [&formatted] {
            ++formatted;
            return 0;
        };
        HR_LOG(category, Verbose, "{}", countFormat());
        expect(eq(formatted, 0));
    });
};
#endif