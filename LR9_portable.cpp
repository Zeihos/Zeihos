// Standalone C++ version of LR9. Same algorithms, tests and memory comparison.
// Windows build uses only KERNEL32; no Visual C++ runtime required.
#ifdef _WIN32
using DWORD = unsigned long;
using HANDLE = void*;
extern "C" {
__declspec(dllimport) HANDLE __stdcall GetStdHandle(DWORD);
__declspec(dllimport) int __stdcall WriteFile(HANDLE, const void*, DWORD, DWORD*, void*);
__declspec(dllimport) int __stdcall ReadFile(HANDLE, void*, DWORD, DWORD*, void*);
__declspec(dllimport) HANDLE __stdcall GetProcessHeap();
__declspec(dllimport) void* __stdcall HeapAlloc(HANDLE,DWORD,unsigned long long);
__declspec(dllimport) int __stdcall HeapFree(HANDLE,DWORD,void*);
__declspec(dllimport) void __stdcall ExitProcess(unsigned int);
}
void print(const char* s) { DWORD n=0,w=0; while(s[n]) ++n; WriteFile(GetStdHandle((DWORD)-11),s,n,&w,nullptr); }
int* allocate(unsigned n) { return n ? (int*)HeapAlloc(GetProcessHeap(),0,4ULL*n) : nullptr; }
void release(int* p) { if(p) HeapFree(GetProcessHeap(),0,p); }
#else
#include <cstdio>
#include <cstdlib>
void print(const char* s) { std::fputs(s,stdout); }
int* allocate(unsigned n) { return n ? (int*)std::malloc(sizeof(int)*n) : nullptr; }
void release(int* p) { std::free(p); }
#endif
void number(long long v) {
    char b[32]; unsigned i=31; b[i]=0;
    unsigned long long a = v<0 ? 0ULL-(unsigned long long)v : (unsigned long long)v;
    do { b[--i]=(char)('0'+a%10); a/=10; } while(a);
    if(v<0) b[--i]='-'; print(b+i);
}
struct SumResult { long long sum; unsigned long long bufferBytes; bool ok; };
SumResult SumBefore(const int* values,unsigned n) {
    int* buffer=allocate(n); if(n && !buffer) return {0,0,false};
    unsigned count=0;
    for(unsigned i=0;i<n;++i) if(values[i]%2==0) buffer[count++]=values[i];
    long long sum=0; for(unsigned i=0;i<count;++i) sum+=buffer[i];
    release(buffer); return {sum,(unsigned long long)n*sizeof(int),true};
}
SumResult SumAfter(const int* values,unsigned n) {
    long long sum=0; for(unsigned i=0;i<n;++i) if(values[i]%2==0) sum+=values[i];
    return {sum,0,true};
}
bool RunTests() {
    const int odd[]={1,3,5}, even[]={2,4,6}, mixed[]={1,2,3,4,5}, neg[]={-4,-3,0,2}, single[]={8}, large[]={2147483646,2147483646};
    struct TestCase { const char* name; const int* input; unsigned size; long long expected; };
    const TestCase cases[]={
        {"Empty",nullptr,0,0},{"Only odd",odd,3,0},{"Only even",even,3,12},
        {"Mixed",mixed,5,6},{"Negative and zero",neg,4,-2},{"Single even",single,1,8},
        {"Large values",large,2,4294967292LL}};
    int passed=0;
    for(const auto& t:cases) {
        auto b=SumBefore(t.input,t.size), a=SumAfter(t.input,t.size);
        bool ok=b.ok && a.ok && b.sum==t.expected && a.sum==t.expected && a.bufferBytes==0;
        print(t.name); print(": expected="); number(t.expected); print(", before="); number(b.sum); print(", after="); number(a.sum); print(ok?" [PASS]\r\n":" [FAIL]\r\n");
        if(ok) ++passed;
    }
    print("Tests: "); number(passed); print("/7 passed\r\n"); return passed==7;
}
int RunLab() {
    print("LAB 9 - Module testing and memory optimization\r\n\r\n");
    bool testsOk=RunTests(); const unsigned n=1000000; int* values=allocate(n);
    if(!values) { print("Allocation failed.\r\n"); return 1; }
    for(unsigned i=0;i<n;++i) values[i]=(int)(i+1);
    auto b=SumBefore(values,n), a=SumAfter(values,n); release(values);
    bool ok=b.ok && a.ok && b.sum==250000500000LL && a.sum==250000500000LL && b.bufferBytes>0 && a.bufferBytes==0;
    print("\r\nMemory comparison (additional array only)\r\nInput size: "); number(n); print(" integers\r\nsizeof(int): "); number(sizeof(int));
    print(" bytes\r\nSum before: "); number(b.sum); print("\r\nSum after:  "); number(a.sum);
    print("\r\nBefore: "); number(b.bufferBytes); print(" bytes\r\nAfter:  "); number(a.bufferBytes);
    print(" bytes\r\nSaved:  "); number(b.bufferBytes-a.bufferBytes); print(" bytes\r\nComparison: "); print(ok?"PASS\r\n":"FAIL\r\n");
    return testsOk && ok ? 0:1;
}
#ifdef _WIN32
extern "C" void mainCRTStartup() { int code=RunLab(); print("\r\nPress Enter to close..."); char c; DWORD read; ReadFile(GetStdHandle((DWORD)-10),&c,1,&read,nullptr); ExitProcess(code); }
#else
int main() { return RunLab(); }
#endif
