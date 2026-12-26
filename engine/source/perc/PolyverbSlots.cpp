#include "PolyverbSlot.hpp"
namespace percsynth
{
PolyverbSlot* makePolyverbSlot0();
PolyverbSlot* makePolyverbSlot1();
PolyverbSlot* makePolyverbSlot2();
PolyverbSlot* makePolyverbSlot3();
PolyverbSlot* makePolyverbSlot4();
PolyverbSlot* makePolyverbSlot5();
PolyverbSlot* makePolyverbSlot6();
PolyverbSlot* makePolyverbSlot7();
PolyverbSlot* makePolyverbSlot8();
PolyverbSlot* makePolyverbSlot9();
PolyverbSlot* makePolyverbSlot10();
PolyverbSlot* makePolyverbSlot11();
PolyverbSlot* makePolyverbSlot12();
PolyverbSlot* makePolyverbSlot13();
PolyverbSlot* makePolyverbSlot14();
PolyverbSlot* makePolyverbSlot15();
PolyverbSlot* polyverbSlot(int slot)
{
    static_assert(kMaxSlots == 16);
    switch (slot)
    {
        case 0: return makePolyverbSlot0();
        case 1: return makePolyverbSlot1();
        case 2: return makePolyverbSlot2();
        case 3: return makePolyverbSlot3();
        case 4: return makePolyverbSlot4();
        case 5: return makePolyverbSlot5();
        case 6: return makePolyverbSlot6();
        case 7: return makePolyverbSlot7();
        case 8: return makePolyverbSlot8();
        case 9: return makePolyverbSlot9();
        case 10: return makePolyverbSlot10();
        case 11: return makePolyverbSlot11();
        case 12: return makePolyverbSlot12();
        case 13: return makePolyverbSlot13();
        case 14: return makePolyverbSlot14();
        case 15: return makePolyverbSlot15();
        default: return nullptr;
    }
}
} // namespace percsynth
