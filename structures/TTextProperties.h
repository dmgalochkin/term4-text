#ifndef TTEXTPROPERTIES_H
#define TTEXTPROPERTIES_H

#include <string>
#include <cstdint>
using namespace std;

enum class ETextFlags : uint64_t
{
    Bold            = 1ULL << 0,
    Italic          = 1ULL << 1,
    Underline       = 1ULL << 2,
    Strikethrough   = 1ULL << 3,
    All             = (1ULL << 4) - 1,
    Unknown         = 1ULL << 63
};

class TTextProperties
{
private:
    uint64_t flags;

public:
    TTextProperties();
    TTextProperties(uint64_t _flags);
    
    void SetProperty(ETextFlags flag);
    void UnsetProperty(ETextFlags flag);
    bool HasProperty(ETextFlags flag) const;
    void ClearAll();
    uint64_t GetFlags() const;
    void SetFlags(uint64_t _flags);
    string ToString() const;
};

#endif // TTEXTPROPERTIES_H