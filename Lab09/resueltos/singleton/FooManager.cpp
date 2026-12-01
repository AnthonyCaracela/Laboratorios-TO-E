#include "FooManager.h"

FooManager* FooManager::m_Inst = nullptr;

FooManager::FooManager() : SampleData(100) {}

void FooManager::Create() {
    static FooManager instancia;
    m_Inst = &instancia;
}
