#include "Core/Assert.h"

#include "Core/Log.h"

#include <cstdlib>

namespace Core::Detail {

void CheckFailed(std::string_view expression, std::string_view message, const char* file,
                 int line) {
    if (message.empty()) {
        HR_LOG(LogCore, Fatal, "Assertion failed: {} ({}:{})", expression, file, line);
    } else {
        HR_LOG(LogCore, Fatal, "Assertion failed: {}: {} ({}:{})", expression, message, file, line);
    }
    // HR_LOG の Fatal で止まるが、[[noreturn]] を満たすために残す
    std::abort();
}

void EnsureFailed(std::string_view expression, const char* file, int line) {
    HR_LOG(LogCore, Error, "Ensure failed: {} ({}:{})", expression, file, line);
}

} // namespace Core::Detail

#ifdef CUNO_TEST
#include <cuno/test.hpp>

static cuno::test::suite tests = [] {
    using namespace cuno::test;

    test("HR_ENSURE returns the value of the expression", [] {
        expect(HR_ENSURE(1 + 1 == 2));
        expect(!HR_ENSURE(1 + 1 == 3));
    });

    test("HR_ENSURE reports a call site only once", [] {
        // 出力先を足して、Ensure の報告を数える
        class CountingSink final : public Core::LogSink {
            public:
                int Reports = 0;
                void Write(const Core::LogRecord& record) override {
                    if (record.Message.starts_with("Ensure failed")) {
                        ++Reports;
                    }
                }
        };
        CountingSink sink;
        Core::AddLogSink(sink);
        for (int i = 0; i < 3; ++i) {
            (void)HR_ENSURE(i < 0);
        }
        Core::RemoveLogSink(sink);
        expect(eq(sink.Reports, 1));
    });

    test("HR_ENSURE keeps returning false after the first report", [] {
        int failures = 0;
        for (int i = 0; i < 3; ++i) {
            if (!HR_ENSURE(i < 0)) {
                ++failures;
            }
        }
        // 報告は 1 回でも、式の値は毎回返す
        expect(eq(failures, 3));
    });

    test("HR_VERIFY evaluates the expression in every build", [] {
        int calls = 0;
        HR_VERIFY(++calls == 1);
        expect(eq(calls, 1));
    });

    test("HR_CHECK passes when the expression is true", [] {
        HR_CHECK(2 > 1);
        HR_CHECKF(2 > 1, "two is {} one", "greater than");
    });
};
#endif
