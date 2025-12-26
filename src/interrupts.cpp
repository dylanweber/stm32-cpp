#include "interrupts.hpp"

InterruptVectorTable::InterruptVectorTable() : vectors{::vectors} {
}

void InterruptVectorTable::SetInterrupt(Type type, void (*func)(void)) {
    this->vectors[static_cast<size_t>(type)] = func;
}

void InterruptVectorTable::Apply() {
    g_SCB->SetVTOR(this->vectors.data());
}
