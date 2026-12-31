#pragma once

enum class ProcessState {
    Idle,
    Stabilizing,
    HeadsPhase,
    BodyPhase,
    Paused,
    Stopped
};

extern ProcessState state;

void updateProcess();
void miganie();
