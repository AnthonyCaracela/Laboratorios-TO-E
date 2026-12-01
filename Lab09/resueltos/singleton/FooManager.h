#ifndef FOOMANAGER_H
#define FOOMANAGER_H

class FooManager {
public:
    int GetSampleData() const { return SampleData; }
    static void Create();
    static FooManager* GetInst() { return m_Inst; }

private:
    FooManager();
    ~FooManager() = default;
    FooManager(const FooManager&) = delete;
    FooManager& operator=(const FooManager&) = delete;

    int SampleData;
    static FooManager* m_Inst;
};

#endif
