#include <iostream>
#include "FooManager.h"

int main() {
    std::cout << "Patron singleton\n";
    FooManager::Create();
    auto* pMyFoo1 = FooManager::GetInst();
    FooManager::Create();
    auto* pMyFoo2 = FooManager::GetInst();

    std::cout << "primera instancia Inst sample data: " << pMyFoo1->GetSampleData()
              << '\n' << pMyFoo1 << '\n';
    std::cout << "¿segunda instancia? Inst sample data: " << pMyFoo2->GetSampleData()
              << '\n' << pMyFoo2 << '\n';
}
