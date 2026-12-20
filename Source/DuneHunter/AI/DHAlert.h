#pragma once

// Times are in game seconds. Hearing can raise suspicion but never authorizes firing.
enum class EDHAlert : unsigned char { Patrol, Suspicious, Combat, Search };

struct FDHAlert
{
    EDHAlert State = EDHAlert::Patrol;
    float VisibleFor = 0;
    float QuietFor = 0;

    void Update(float Delta, bool Visible, bool Heard, float ConfirmDelay, float SearchDuration)
    {
        if (Visible)
        {
            QuietFor = 0;
            VisibleFor += Delta;
            if (State == EDHAlert::Combat || VisibleFor >= ConfirmDelay)
            {
                State = EDHAlert::Combat;
            }
            else
            {
                State = EDHAlert::Suspicious;
            }
            return;
        }

        VisibleFor = 0;
        if (Heard)
        {
            QuietFor = 0;
            State = State == EDHAlert::Patrol ? EDHAlert::Suspicious : EDHAlert::Search;
            return;
        }
        QuietFor += Delta;
        if (State == EDHAlert::Combat || (State == EDHAlert::Suspicious && QuietFor >= ConfirmDelay))
        {
            State = EDHAlert::Search;
            QuietFor = 0;
        }
        else if (State == EDHAlert::Search && QuietFor >= SearchDuration)
        {
            State = EDHAlert::Patrol;
        }
    }
};
