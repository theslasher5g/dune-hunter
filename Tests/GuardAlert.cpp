// Standalone checks for the same decision code compiled into the AI controller.
#include "../Source/DuneHunter/AI/DHAlert.h"
#include <cassert>

int main()
{
    FDHAlert Guard;
    auto Step = [&](float Time, bool Seen = false, bool Heard = false)
    {
        Guard.Update(Time, Seen, Heard, 1.f, 5.f);
        return Guard.State;
    };
    assert(Step(10) == EDHAlert::Patrol);
    assert(Step(0, false, true) == EDHAlert::Suspicious);
    assert(Step(1) == EDHAlert::Search);
    assert(Step(4) == EDHAlert::Search);
    assert(Step(1) == EDHAlert::Patrol);

    assert(Step(0.75f, true) == EDHAlert::Suspicious);
    Step(0.1f);
    assert(Step(0.5f, true) == EDHAlert::Suspicious);
    assert(Step(0.5f, true) == EDHAlert::Combat);
    assert(Step(0.1f, true, true) == EDHAlert::Combat);
    assert(Step(0.1f) == EDHAlert::Search);
    assert(Step(4.f, false, true) == EDHAlert::Search);
    assert(Step(4.f) == EDHAlert::Search);
    assert(Step(1.f) == EDHAlert::Patrol);
}
