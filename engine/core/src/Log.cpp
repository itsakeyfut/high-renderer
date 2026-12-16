#include "Core/Log.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <vector>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

HR_DEFINE_LOG_CATEGORY(LogCore, Log);

namespace Core {

namespace {

// 標準エラー出力
class ConsoleLogSink final : public LogSink {
  public:
    void Write(const LogRecord& record) override {
        std::fwrite(record.Line.data(), 1, record.Line.size(), stderr);
        std::fputc('\n', stderr);
    }
};

// Visual Studio の出力ウィンドウ
class DebuggerLogSink final : public LogSink {
  public:
    void Write(const LogRecord& record) override {
        const std::string line = std::string(record.Line) + '\n';
        OutputDebugStringA(line.c_str());
    }
};

// 出力先の一覧。静的な初期化の途中でログを書いても使えるよう、関数の中の static にする
struct SinkRegistry {
    std::mutex Mutex;
    std::vector<LogSink*> Sinks;

    SinkRegistry() {
        static ConsoleLogSink s_Console;
        static DebuggerLogSink s_Debugger;
        Sinks = {&s_Console, &s_Debugger};
    }
};

SinkRegistry& GetSinkRegistry() {
    static SinkRegistry s_Registry;
    return s_Registry;
}

std::string CurrentTimestamp() {
    const auto now = std::chrono::current_zone()->to_local(std::chrono::system_clock::now());
    // 秒の小数部はミリ秒まで
    return std::format("{:%H:%M:%S}", std::chrono::floor<std::chrono::milliseconds>(now));
}

} // namespace

void AddLogSink(LogSink& sink) {
    SinkRegistry& registry = GetSinkRegistry();
    std::scoped_lock lock(registry.Mutex);
    registry.Sinks.push_back(&sink);
}

void RemoveLogSink(LogSink& sink) {
    SinkRegistry& registry = GetSinkRegistry();
    std::scoped_lock lock(registry.Mutex);
    std::erase(registry.Sinks, &sink);
}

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

std::string FormatLogLine(std::string_view timestamp, const LogCategory& category,
                          LogVerbosity verbosity, std::string_view message) {
    // UE と同じく、Log の詳細度では "Log:" を省く
    if (verbosity == LogVerbosity::Log) {
        return std::format("[{}] {}: {}", timestamp, category.GetName(), message);
    }
    return std::format("[{}] {}: {}: {}", timestamp, category.GetName(), ToString(verbosity),
                       message);
}

void WriteLog(const LogCategory& category, LogVerbosity verbosity, std::string_view message) {
    const std::string line = FormatLogLine(CurrentTimestamp(), category, verbosity, message);
    const LogRecord record{category, verbosity, message, line};
    {
        // 複数のスレッドから書いても、行が混ざらないようにする
        SinkRegistry& registry = GetSinkRegistry();
        std::scoped_lock lock(registry.Mutex);
        for (LogSink* sink : registry.Sinks) {
            sink->Write(record);
        }
    }

    if (verbosity == LogVerbosity::Fatal) {
        if (IsDebuggerPresent()) {
            __debugbreak();
        }
        std::abort();
    }
}

} // namespace Core

#ifdef CUNO_TEST
#include <cuno/test.hpp>

namespace {

// 受け取ったログの本文を残す出力先
class CaptureLogSink final : public Core::LogSink {
  public:
    std::vector<std::string> Messages;

    void Write(const Core::LogRecord& record) override { Messages.emplace_back(record.Message); }
};

} // namespace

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

    test("added sink receives messages until it is removed", [] {
        LogCategory category{"LogTest", LogVerbosity::Log};
        CaptureLogSink sink;
        Core::AddLogSink(sink);
        HR_LOG(category, Warning, "first {}", 1);
        Core::RemoveLogSink(sink);
        HR_LOG(category, Warning, "second");

        require(eq(sink.Messages.size(), std::size_t{1}));
        expect(eq(sink.Messages[0], std::string("first 1")));
    });
};
#endif
