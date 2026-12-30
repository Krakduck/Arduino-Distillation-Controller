#pragma once

enum class ProcessState {
    Idle,
    Stabilizing,
    HeadsPhase,
    BodyPhase,
    Paused,
    Stopped
};

void updateProcess();
void miganie();
