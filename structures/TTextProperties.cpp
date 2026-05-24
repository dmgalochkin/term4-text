#include "TTextProperties.h"

TTextProperties::TTextProperties() : flags(0) {}

TTextProperties::TTextProperties(uint64_t _flags) : flags(_flags) {}

void TTextProperties::SetProperty(ETextFlags flag)
{
    flags |= static_cast<uint64_t>(flag);
}

void TTextProperties::UnsetProperty(ETextFlags flag)
{
    flags &= ~static_cast<uint64_t>(flag);
}

bool TTextProperties::HasProperty(ETextFlags flag) const
{
    return (flags & static_cast<uint64_t>(flag)) != 0;
}

void TTextProperties::ClearAll()
{
    flags = 0;
}

uint64_t TTextProperties::GetFlags() const
{
    return flags;
}

void TTextProperties::SetFlags(uint64_t _flags)
{
    flags = _flags;
}

string TTextProperties::ToString() const
{
    string result = "";
    if (HasProperty(ETextFlags::Bold)) result += "Bold ";
    if (HasProperty(ETextFlags::Italic)) result += "Italic ";
    if (HasProperty(ETextFlags::Underline)) result += "Underline ";
    if (HasProperty(ETextFlags::Strikethrough)) result += "Strikethrough ";
    return result;
}