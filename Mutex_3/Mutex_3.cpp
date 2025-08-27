#include <algorithm>
#include <mutex>

class Data
{
public:
    int Num = 0;
    std::mutex Mutex;
};

void SwapLock(Data& A, Data& B)
{
    std::lock(A.Mutex, B.Mutex);
    std::lock_guard<std::mutex> LockA(A.Mutex, std::adopt_lock);
    std::lock_guard<std::mutex> LockB(B.Mutex, std::adopt_lock);
    std::swap(A.Num, B.Num);
}

void SwapScoped(Data& A, Data& B)
{
    std::scoped_lock lock(A.Mutex, B.Mutex);
    std::swap(A.Num, B.Num);
}

void SwapUnique(Data& A, Data& B)
{
    std::unique_lock<std::mutex> LockA(A.Mutex, std::defer_lock);
    std::unique_lock<std::mutex> LockB(B.Mutex, std::defer_lock);
    std::lock(LockA, LockB);
    std::swap(A.Num, B.Num);
}

int main()
{
    Data A;
    Data B;
}
