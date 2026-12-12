#include "Core/Timer.h"

namespace Core {

double Stopwatch::GetElapsedSeconds() const {
    return std::chrono::duration<double>(Clock::now() - m_Start).count();
}

double Stopwatch::Restart() {
    const Clock::time_point now = Clock::now();
    const double elapsed = std::chrono::duration<double>(now - m_Start).count();
    m_Start = now;
    return elapsed;
}

} // namespace Core

#ifdef CUNO_TEST
#include <cuno/test.hpp>

#include <thread>

static cuno::test::suite tests = [] {
    using namespace cuno::test;

    test("elapsed time covers a sleep", [] {
        Core::Stopwatch stopwatch;
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        // sleep_for は指定より短くならない
        expect(ge(stopwatch.GetElapsedSeconds(), 0.020));
    });

    test("restart measures from the restart point", [] {
        Core::Stopwatch stopwatch;
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        const double first = stopwatch.Restart();
        expect(ge(first, 0.020));
        // 測り直した直後は、さっきの経過時間より短い
        expect(lt(stopwatch.GetElapsedSeconds(), first));
    });
};
#endif
