// The hand-written VFP assembly of sead's math (the *CalcCtr functions on the nn::math types): the
// bodies are copied from ACNL USA 1.5 (orig/0004000000086300/code.elf) as naked functions, like
// nn::math's *Asm. Literal loads and branches use local labels; each function has its own literals
// (the original shares some pools between neighbouring functions).

#include "sead/seadMathCalcCommon.h"

namespace sead {
// the table of 256 steps per turn (and the first again): sin, its change to the next step, cos, its
// change (name is ours)
// 0x008C9AF4
extern const MathSinCosEntry s_MathSinCosTable[257] = {
    {0.0f, 0.024541229f, 1.0f, -0.00030118131f},
    {0.024541229f, 0.0245264452f, 0.999698818f, -0.000903362466f},
    {0.0490676761f, 0.0244968887f, 0.99879545f, -0.00150499947f},
    {0.0735645667f, 0.0244525764f, 0.997290432f, -0.00210573012f},
    {0.0980171412f, 0.0243935343f, 0.99518472f, -0.00270519196f},
    {0.122410677f, 0.0243197996f, 0.992479563f, -0.00330302469f},
    {0.146730468f, 0.0242314134f, 0.989176512f, -0.00389886764f},
    {0.170961887f, 0.0241284333f, 0.985277653f, -0.00449236203f},
    {0.195090324f, 0.024010919f, 0.980785251f, -0.00508315023f},
    {0.219101235f, 0.0238789394f, 0.975702107f, -0.00567087671f},
    {0.242980182f, 0.0237325784f, 0.970031261f, -0.00625518756f},
    {0.266712755f, 0.0235719196f, 0.963776052f, -0.00683573028f},
    {0.290284663f, 0.0233970638f, 0.956940353f, -0.00741215516f},
    {0.313681751f, 0.0232081134f, 0.949528158f, -0.00798411574f},
    {0.336889863f, 0.0230051838f, 0.941544056f, -0.00855126604f},
    {0.359895051f, 0.0227883961f, 0.932992816f, -0.00911326613f},
    {0.382683426f, 0.0225578807f, 0.923879504f, -0.00966977701f},
    {0.405241311f, 0.0223137792f, 0.914209783f, -0.0102204625f},
    {0.427555084f, 0.0220562369f, 0.903989315f, -0.0107649919f},
    {0.449611336f, 0.0217854064f, 0.893224299f, -0.0113030365f},
    {0.471396744f, 0.0215014555f, 0.881921291f, -0.0118342731f},
    {0.492898196f, 0.0212045517f, 0.870086968f, -0.0123583814f},
    {0.514102757f, 0.0208948757f, 0.857728601f, -0.0128750447f},
    {0.534997642f, 0.0205726139f, 0.84485358f, -0.0133839529f},
    {0.555570245f, 0.0202379581f, 0.831469595f, -0.0138847996f},
    {0.575808167f, 0.019891113f, 0.817584813f, -0.014377282f},
    {0.59569931f, 0.0195322856f, 0.803207517f, -0.0148611041f},
    {0.615231574f, 0.0191616938f, 0.78834641f, -0.0153359743f},
    {0.634393275f, 0.0187795591f, 0.773010433f, -0.0158016067f},
    {0.653172851f, 0.0183861125f, 0.757208824f, -0.0162577219f},
    {0.671558976f, 0.0179815907f, 0.740951121f, -0.0167040415f},
    {0.689540565f, 0.0175662357f, 0.724247098f, -0.0171403009f},
    {0.707106769f, 0.0171403009f, 0.707106769f, -0.0175662357f},
    {0.724247098f, 0.0167040415f, 0.689540565f, -0.0179815907f},
    {0.740951121f, 0.0162577219f, 0.671558976f, -0.0183861125f},
    {0.757208824f, 0.0158016067f, 0.653172851f, -0.0187795591f},
    {0.773010433f, 0.0153359743f, 0.634393275f, -0.0191616938f},
    {0.78834641f, 0.0148611041f, 0.615231574f, -0.0195322856f},
    {0.803207517f, 0.014377282f, 0.59569931f, -0.019891113f},
    {0.817584813f, 0.0138847996f, 0.575808167f, -0.0202379581f},
    {0.831469595f, 0.0133839529f, 0.555570245f, -0.0205726139f},
    {0.84485358f, 0.0128750447f, 0.534997642f, -0.0208948757f},
    {0.857728601f, 0.0123583814f, 0.514102757f, -0.0212045517f},
    {0.870086968f, 0.0118342731f, 0.492898196f, -0.0215014555f},
    {0.881921291f, 0.0113030365f, 0.471396744f, -0.0217854064f},
    {0.893224299f, 0.0107649919f, 0.449611336f, -0.0220562369f},
    {0.903989315f, 0.0102204625f, 0.427555084f, -0.0223137792f},
    {0.914209783f, 0.00966977701f, 0.405241311f, -0.0225578807f},
    {0.923879504f, 0.00911326613f, 0.382683426f, -0.0227883961f},
    {0.932992816f, 0.00855126604f, 0.359895051f, -0.0230051838f},
    {0.941544056f, 0.00798411574f, 0.336889863f, -0.0232081134f},
    {0.949528158f, 0.00741215516f, 0.313681751f, -0.0233970638f},
    {0.956940353f, 0.00683573028f, 0.290284663f, -0.0235719196f},
    {0.963776052f, 0.00625518756f, 0.266712755f, -0.0237325784f},
    {0.970031261f, 0.00567087671f, 0.242980182f, -0.0238789394f},
    {0.975702107f, 0.00508315023f, 0.219101235f, -0.024010919f},
    {0.980785251f, 0.00449236203f, 0.195090324f, -0.0241284333f},
    {0.985277653f, 0.00389886764f, 0.170961887f, -0.0242314134f},
    {0.989176512f, 0.00330302469f, 0.146730468f, -0.0243197996f},
    {0.992479563f, 0.00270519196f, 0.122410677f, -0.0243935343f},
    {0.99518472f, 0.00210573012f, 0.0980171412f, -0.0244525764f},
    {0.997290432f, 0.00150499947f, 0.0735645667f, -0.0244968887f},
    {0.99879545f, 0.000903362466f, 0.0490676761f, -0.0245264452f},
    {0.999698818f, 0.00030118131f, 0.024541229f, -0.024541229f},
    {1.0f, -0.00030118131f, 0.0f, -0.024541229f},
    {0.999698818f, -0.000903362466f, -0.024541229f, -0.0245264452f},
    {0.99879545f, -0.00150499947f, -0.0490676761f, -0.0244968887f},
    {0.997290432f, -0.00210573012f, -0.0735645667f, -0.0244525764f},
    {0.99518472f, -0.00270519196f, -0.0980171412f, -0.0243935343f},
    {0.992479563f, -0.00330302469f, -0.122410677f, -0.0243197996f},
    {0.989176512f, -0.00389886764f, -0.146730468f, -0.0242314134f},
    {0.985277653f, -0.00449236203f, -0.170961887f, -0.0241284333f},
    {0.980785251f, -0.00508315023f, -0.195090324f, -0.024010919f},
    {0.975702107f, -0.00567087671f, -0.219101235f, -0.0238789394f},
    {0.970031261f, -0.00625518756f, -0.242980182f, -0.0237325784f},
    {0.963776052f, -0.00683573028f, -0.266712755f, -0.0235719196f},
    {0.956940353f, -0.00741215516f, -0.290284663f, -0.0233970638f},
    {0.949528158f, -0.00798411574f, -0.313681751f, -0.0232081134f},
    {0.941544056f, -0.00855126604f, -0.336889863f, -0.0230051838f},
    {0.932992816f, -0.00911326613f, -0.359895051f, -0.0227883961f},
    {0.923879504f, -0.00966977701f, -0.382683426f, -0.0225578807f},
    {0.914209783f, -0.0102204625f, -0.405241311f, -0.0223137792f},
    {0.903989315f, -0.0107649919f, -0.427555084f, -0.0220562369f},
    {0.893224299f, -0.0113030365f, -0.449611336f, -0.0217854064f},
    {0.881921291f, -0.0118342731f, -0.471396744f, -0.0215014555f},
    {0.870086968f, -0.0123583814f, -0.492898196f, -0.0212045517f},
    {0.857728601f, -0.0128750447f, -0.514102757f, -0.0208948757f},
    {0.84485358f, -0.0133839529f, -0.534997642f, -0.0205726139f},
    {0.831469595f, -0.0138847996f, -0.555570245f, -0.0202379581f},
    {0.817584813f, -0.014377282f, -0.575808167f, -0.019891113f},
    {0.803207517f, -0.0148611041f, -0.59569931f, -0.0195322856f},
    {0.78834641f, -0.0153359743f, -0.615231574f, -0.0191616938f},
    {0.773010433f, -0.0158016067f, -0.634393275f, -0.0187795591f},
    {0.757208824f, -0.0162577219f, -0.653172851f, -0.0183861125f},
    {0.740951121f, -0.0167040415f, -0.671558976f, -0.0179815907f},
    {0.724247098f, -0.0171403009f, -0.689540565f, -0.0175662357f},
    {0.707106769f, -0.0175662357f, -0.707106769f, -0.0171403009f},
    {0.689540565f, -0.0179815907f, -0.724247098f, -0.0167040415f},
    {0.671558976f, -0.0183861125f, -0.740951121f, -0.0162577219f},
    {0.653172851f, -0.0187795591f, -0.757208824f, -0.0158016067f},
    {0.634393275f, -0.0191616938f, -0.773010433f, -0.0153359743f},
    {0.615231574f, -0.0195322856f, -0.78834641f, -0.0148611041f},
    {0.59569931f, -0.019891113f, -0.803207517f, -0.014377282f},
    {0.575808167f, -0.0202379581f, -0.817584813f, -0.0138847996f},
    {0.555570245f, -0.0205726139f, -0.831469595f, -0.0133839529f},
    {0.534997642f, -0.0208948757f, -0.84485358f, -0.0128750447f},
    {0.514102757f, -0.0212045517f, -0.857728601f, -0.0123583814f},
    {0.492898196f, -0.0215014555f, -0.870086968f, -0.0118342731f},
    {0.471396744f, -0.0217854064f, -0.881921291f, -0.0113030365f},
    {0.449611336f, -0.0220562369f, -0.893224299f, -0.0107649919f},
    {0.427555084f, -0.0223137792f, -0.903989315f, -0.0102204625f},
    {0.405241311f, -0.0225578807f, -0.914209783f, -0.00966977701f},
    {0.382683426f, -0.0227883961f, -0.923879504f, -0.00911326613f},
    {0.359895051f, -0.0230051838f, -0.932992816f, -0.00855126604f},
    {0.336889863f, -0.0232081134f, -0.941544056f, -0.00798411574f},
    {0.313681751f, -0.0233970638f, -0.949528158f, -0.00741215516f},
    {0.290284663f, -0.0235719196f, -0.956940353f, -0.00683573028f},
    {0.266712755f, -0.0237325784f, -0.963776052f, -0.00625518756f},
    {0.242980182f, -0.0238789394f, -0.970031261f, -0.00567087671f},
    {0.219101235f, -0.024010919f, -0.975702107f, -0.00508315023f},
    {0.195090324f, -0.0241284333f, -0.980785251f, -0.00449236203f},
    {0.170961887f, -0.0242314134f, -0.985277653f, -0.00389886764f},
    {0.146730468f, -0.0243197996f, -0.989176512f, -0.00330302469f},
    {0.122410677f, -0.0243935343f, -0.992479563f, -0.00270519196f},
    {0.0980171412f, -0.0244525764f, -0.99518472f, -0.00210573012f},
    {0.0735645667f, -0.0244968887f, -0.997290432f, -0.00150499947f},
    {0.0490676761f, -0.0245264452f, -0.99879545f, -0.000903362466f},
    {0.024541229f, -0.024541229f, -0.999698818f, -0.00030118131f},
    {0.0f, -0.024541229f, -1.0f, 0.00030118131f},
    {-0.024541229f, -0.0245264452f, -0.999698818f, 0.000903362466f},
    {-0.0490676761f, -0.0244968887f, -0.99879545f, 0.00150499947f},
    {-0.0735645667f, -0.0244525764f, -0.997290432f, 0.00210573012f},
    {-0.0980171412f, -0.0243935343f, -0.99518472f, 0.00270519196f},
    {-0.122410677f, -0.0243197996f, -0.992479563f, 0.00330302469f},
    {-0.146730468f, -0.0242314134f, -0.989176512f, 0.00389886764f},
    {-0.170961887f, -0.0241284333f, -0.985277653f, 0.00449236203f},
    {-0.195090324f, -0.024010919f, -0.980785251f, 0.00508315023f},
    {-0.219101235f, -0.0238789394f, -0.975702107f, 0.00567087671f},
    {-0.242980182f, -0.0237325784f, -0.970031261f, 0.00625518756f},
    {-0.266712755f, -0.0235719196f, -0.963776052f, 0.00683573028f},
    {-0.290284663f, -0.0233970638f, -0.956940353f, 0.00741215516f},
    {-0.313681751f, -0.0232081134f, -0.949528158f, 0.00798411574f},
    {-0.336889863f, -0.0230051838f, -0.941544056f, 0.00855126604f},
    {-0.359895051f, -0.0227883961f, -0.932992816f, 0.00911326613f},
    {-0.382683426f, -0.0225578807f, -0.923879504f, 0.00966977701f},
    {-0.405241311f, -0.0223137792f, -0.914209783f, 0.0102204625f},
    {-0.427555084f, -0.0220562369f, -0.903989315f, 0.0107649919f},
    {-0.449611336f, -0.0217854064f, -0.893224299f, 0.0113030365f},
    {-0.471396744f, -0.0215014555f, -0.881921291f, 0.0118342731f},
    {-0.492898196f, -0.0212045517f, -0.870086968f, 0.0123583814f},
    {-0.514102757f, -0.0208948757f, -0.857728601f, 0.0128750447f},
    {-0.534997642f, -0.0205726139f, -0.84485358f, 0.0133839529f},
    {-0.555570245f, -0.0202379581f, -0.831469595f, 0.0138847996f},
    {-0.575808167f, -0.019891113f, -0.817584813f, 0.014377282f},
    {-0.59569931f, -0.0195322856f, -0.803207517f, 0.0148611041f},
    {-0.615231574f, -0.0191616938f, -0.78834641f, 0.0153359743f},
    {-0.634393275f, -0.0187795591f, -0.773010433f, 0.0158016067f},
    {-0.653172851f, -0.0183861125f, -0.757208824f, 0.0162577219f},
    {-0.671558976f, -0.0179815907f, -0.740951121f, 0.0167040415f},
    {-0.689540565f, -0.0175662357f, -0.724247098f, 0.0171403009f},
    {-0.707106769f, -0.0171403009f, -0.707106769f, 0.0175662357f},
    {-0.724247098f, -0.0167040415f, -0.689540565f, 0.0179815907f},
    {-0.740951121f, -0.0162577219f, -0.671558976f, 0.0183861125f},
    {-0.757208824f, -0.0158016067f, -0.653172851f, 0.0187795591f},
    {-0.773010433f, -0.0153359743f, -0.634393275f, 0.0191616938f},
    {-0.78834641f, -0.0148611041f, -0.615231574f, 0.0195322856f},
    {-0.803207517f, -0.014377282f, -0.59569931f, 0.019891113f},
    {-0.817584813f, -0.0138847996f, -0.575808167f, 0.0202379581f},
    {-0.831469595f, -0.0133839529f, -0.555570245f, 0.0205726139f},
    {-0.84485358f, -0.0128750447f, -0.534997642f, 0.0208948757f},
    {-0.857728601f, -0.0123583814f, -0.514102757f, 0.0212045517f},
    {-0.870086968f, -0.0118342731f, -0.492898196f, 0.0215014555f},
    {-0.881921291f, -0.0113030365f, -0.471396744f, 0.0217854064f},
    {-0.893224299f, -0.0107649919f, -0.449611336f, 0.0220562369f},
    {-0.903989315f, -0.0102204625f, -0.427555084f, 0.0223137792f},
    {-0.914209783f, -0.00966977701f, -0.405241311f, 0.0225578807f},
    {-0.923879504f, -0.00911326613f, -0.382683426f, 0.0227883961f},
    {-0.932992816f, -0.00855126604f, -0.359895051f, 0.0230051838f},
    {-0.941544056f, -0.00798411574f, -0.336889863f, 0.0232081134f},
    {-0.949528158f, -0.00741215516f, -0.313681751f, 0.0233970638f},
    {-0.956940353f, -0.00683573028f, -0.290284663f, 0.0235719196f},
    {-0.963776052f, -0.00625518756f, -0.266712755f, 0.0237325784f},
    {-0.970031261f, -0.00567087671f, -0.242980182f, 0.0238789394f},
    {-0.975702107f, -0.00508315023f, -0.219101235f, 0.024010919f},
    {-0.980785251f, -0.00449236203f, -0.195090324f, 0.0241284333f},
    {-0.985277653f, -0.00389886764f, -0.170961887f, 0.0242314134f},
    {-0.989176512f, -0.00330302469f, -0.146730468f, 0.0243197996f},
    {-0.992479563f, -0.00270519196f, -0.122410677f, 0.0243935343f},
    {-0.99518472f, -0.00210573012f, -0.0980171412f, 0.0244525764f},
    {-0.997290432f, -0.00150499947f, -0.0735645667f, 0.0244968887f},
    {-0.99879545f, -0.000903362466f, -0.0490676761f, 0.0245264452f},
    {-0.999698818f, -0.00030118131f, -0.024541229f, 0.024541229f},
    {-1.0f, 0.00030118131f, 0.0f, 0.024541229f},
    {-0.999698818f, 0.000903362466f, 0.024541229f, 0.0245264452f},
    {-0.99879545f, 0.00150499947f, 0.0490676761f, 0.0244968887f},
    {-0.997290432f, 0.00210573012f, 0.0735645667f, 0.0244525764f},
    {-0.99518472f, 0.00270519196f, 0.0980171412f, 0.0243935343f},
    {-0.992479563f, 0.00330302469f, 0.122410677f, 0.0243197996f},
    {-0.989176512f, 0.00389886764f, 0.146730468f, 0.0242314134f},
    {-0.985277653f, 0.00449236203f, 0.170961887f, 0.0241284333f},
    {-0.980785251f, 0.00508315023f, 0.195090324f, 0.024010919f},
    {-0.975702107f, 0.00567087671f, 0.219101235f, 0.0238789394f},
    {-0.970031261f, 0.00625518756f, 0.242980182f, 0.0237325784f},
    {-0.963776052f, 0.00683573028f, 0.266712755f, 0.0235719196f},
    {-0.956940353f, 0.00741215516f, 0.290284663f, 0.0233970638f},
    {-0.949528158f, 0.00798411574f, 0.313681751f, 0.0232081134f},
    {-0.941544056f, 0.00855126604f, 0.336889863f, 0.0230051838f},
    {-0.932992816f, 0.00911326613f, 0.359895051f, 0.0227883961f},
    {-0.923879504f, 0.00966977701f, 0.382683426f, 0.0225578807f},
    {-0.914209783f, 0.0102204625f, 0.405241311f, 0.0223137792f},
    {-0.903989315f, 0.0107649919f, 0.427555084f, 0.0220562369f},
    {-0.893224299f, 0.0113030365f, 0.449611336f, 0.0217854064f},
    {-0.881921291f, 0.0118342731f, 0.471396744f, 0.0215014555f},
    {-0.870086968f, 0.0123583814f, 0.492898196f, 0.0212045517f},
    {-0.857728601f, 0.0128750447f, 0.514102757f, 0.0208948757f},
    {-0.84485358f, 0.0133839529f, 0.534997642f, 0.0205726139f},
    {-0.831469595f, 0.0138847996f, 0.555570245f, 0.0202379581f},
    {-0.817584813f, 0.014377282f, 0.575808167f, 0.019891113f},
    {-0.803207517f, 0.0148611041f, 0.59569931f, 0.0195322856f},
    {-0.78834641f, 0.0153359743f, 0.615231574f, 0.0191616938f},
    {-0.773010433f, 0.0158016067f, 0.634393275f, 0.0187795591f},
    {-0.757208824f, 0.0162577219f, 0.653172851f, 0.0183861125f},
    {-0.740951121f, 0.0167040415f, 0.671558976f, 0.0179815907f},
    {-0.724247098f, 0.0171403009f, 0.689540565f, 0.0175662357f},
    {-0.707106769f, 0.0175662357f, 0.707106769f, 0.0171403009f},
    {-0.689540565f, 0.0179815907f, 0.724247098f, 0.0167040415f},
    {-0.671558976f, 0.0183861125f, 0.740951121f, 0.0162577219f},
    {-0.653172851f, 0.0187795591f, 0.757208824f, 0.0158016067f},
    {-0.634393275f, 0.0191616938f, 0.773010433f, 0.0153359743f},
    {-0.615231574f, 0.0195322856f, 0.78834641f, 0.0148611041f},
    {-0.59569931f, 0.019891113f, 0.803207517f, 0.014377282f},
    {-0.575808167f, 0.0202379581f, 0.817584813f, 0.0138847996f},
    {-0.555570245f, 0.0205726139f, 0.831469595f, 0.0133839529f},
    {-0.534997642f, 0.0208948757f, 0.84485358f, 0.0128750447f},
    {-0.514102757f, 0.0212045517f, 0.857728601f, 0.0123583814f},
    {-0.492898196f, 0.0215014555f, 0.870086968f, 0.0118342731f},
    {-0.471396744f, 0.0217854064f, 0.881921291f, 0.0113030365f},
    {-0.449611336f, 0.0220562369f, 0.893224299f, 0.0107649919f},
    {-0.427555084f, 0.0223137792f, 0.903989315f, 0.0102204625f},
    {-0.405241311f, 0.0225578807f, 0.914209783f, 0.00966977701f},
    {-0.382683426f, 0.0227883961f, 0.923879504f, 0.00911326613f},
    {-0.359895051f, 0.0230051838f, 0.932992816f, 0.00855126604f},
    {-0.336889863f, 0.0232081134f, 0.941544056f, 0.00798411574f},
    {-0.313681751f, 0.0233970638f, 0.949528158f, 0.00741215516f},
    {-0.290284663f, 0.0235719196f, 0.956940353f, 0.00683573028f},
    {-0.266712755f, 0.0237325784f, 0.963776052f, 0.00625518756f},
    {-0.242980182f, 0.0238789394f, 0.970031261f, 0.00567087671f},
    {-0.219101235f, 0.024010919f, 0.975702107f, 0.00508315023f},
    {-0.195090324f, 0.0241284333f, 0.980785251f, 0.00449236203f},
    {-0.170961887f, 0.0242314134f, 0.985277653f, 0.00389886764f},
    {-0.146730468f, 0.0243197996f, 0.989176512f, 0.00330302469f},
    {-0.122410677f, 0.0243935343f, 0.992479563f, 0.00270519196f},
    {-0.0980171412f, 0.0244525764f, 0.99518472f, 0.00210573012f},
    {-0.0735645667f, 0.0244968887f, 0.997290432f, 0.00150499947f},
    {-0.0490676761f, 0.0245264452f, 0.99879545f, 0.000903362466f},
    {-0.024541229f, 0.024541229f, 0.999698818f, 0.00030118131f},
    {0.0f, 0.024541229f, 1.0f, -0.00030118131f},
};

// the angle index of atan(i / 128) for i = 0..128 (one turn = 2^32) and the change to the next entry
// (name is ours)
// 0x008CAB04
extern const MathAtanEntry s_MathAtanTable[129] = {
    {0x00000000, 5340245.0f},
    {0x00517C55, 5339593.0f},
    {0x00A2F61E, 5338290.0f},
    {0x00F46AD0, 5336337.0f},
    {0x0145D7E1, 5333734.0f},
    {0x01973AC7, 5330485.0f},
    {0x01E890FC, 5326591.0f},
    {0x0239D7FB, 5322056.0f},
    {0x028B0D43, 5316880.0f},
    {0x02DC2E53, 5311072.0f},
    {0x032D38B3, 5304632.0f},
    {0x037E29EB, 5297566.0f},
    {0x03CEFF89, 5289880.0f},
    {0x041FB721, 5281577.0f},
    {0x04704E4A, 5272666.0f},
    {0x04C0C2A4, 5263152.0f},
    {0x051111D4, 5253040.0f},
    {0x05613984, 5242339.0f},
    {0x05B13767, 5231056.0f},
    {0x06010937, 5219199.0f},
    {0x0650ACB6, 5206776.0f},
    {0x06A01FAE, 5193795.0f},
    {0x06EF5FF1, 5180265.0f},
    {0x073E6B5A, 5166196.0f},
    {0x078D3FCE, 5151596.0f},
    {0x07DBDB3A, 5136474.0f},
    {0x082A3B94, 5120843.0f},
    {0x08785EDF, 5104710.0f},
    {0x08C64325, 5088087.0f},
    {0x0913E67C, 5070983.0f},
    {0x09614703, 5053411.0f},
    {0x09AE62E6, 5035381.0f},
    {0x09FB385B, 5016903.0f},
    {0x0A47C5A2, 4997989.0f},
    {0x0A940907, 4978650.0f},
    {0x0AE000E1, 4958900.0f},
    {0x0B2BAB95, 4938746.0f},
    {0x0B77078F, 4918204.0f},
    {0x0BC2134B, 4897283.0f},
    {0x0C0CCD4E, 4875996.0f},
    {0x0C57342A, 4854354.0f},
    {0x0CA1467C, 4832371.0f},
    {0x0CEB02EF, 4810055.0f},
    {0x0D346836, 4787422.0f},
    {0x0D7D7514, 4764482.0f},
    {0x0DC62856, 4741246.0f},
    {0x0E0E80D4, 4717727.0f},
    {0x0E567D73, 4693937.0f},
    {0x0E9E1D24, 4669886.0f},
    {0x0EE55EE2, 4645588.0f},
    {0x0F2C41B6, 4621054.0f},
    {0x0F72C4B4, 4596293.0f},
    {0x0FB8E6F9, 4571319.0f},
    {0x0FFEA7B0, 4546143.0f},
    {0x1044060F, 4520775.0f},
    {0x10890156, 4495227.0f},
    {0x10CD98D1, 4469509.0f},
    {0x1111CBD6, 4443632.0f},
    {0x115599C6, 4417608.0f},
    {0x1199020E, 4391445.0f},
    {0x11DC0423, 4365155.0f},
    {0x121E9F86, 4338747.0f},
    {0x1260D3C1, 4312233.0f},
    {0x12A2A06A, 4285619.0f},
    {0x12E4051D, 4258919.0f},
    {0x13250184, 4232138.0f},
    {0x1365954E, 4205290.0f},
    {0x13A5C038, 4178379.0f},
    {0x13E58203, 4151418.0f},
    {0x1424DA7D, 4124413.0f},
    {0x1463C97A, 4097373.0f},
    {0x14A24ED7, 4070307.0f},
    {0x14E06A7A, 4043223.0f},
    {0x151E1C51, 4016127.0f},
    {0x155B6450, 3989029.0f},
    {0x15984275, 3961935.0f},
    {0x15D4B6C4, 3934853.0f},
    {0x1610C149, 3907789.0f},
    {0x164C6216, 3880751.0f},
    {0x16879945, 3853745.0f},
    {0x16C266F6, 3826778.0f},
    {0x16FCCB50, 3799855.0f},
    {0x1736C67F, 3772982.0f},
    {0x177058B5, 3746167.0f},
    {0x17A9822C, 3719414.0f},
    {0x17E24322, 3692729.0f},
    {0x181A9BDB, 3666115.0f},
    {0x18528C9E, 3639581.0f},
    {0x188A15BB, 3613130.0f},
    {0x18C13785, 3586765.0f},
    {0x18F7F252, 3560493.0f},
    {0x192E467F, 3534318.0f},
    {0x1964346D, 3508243.0f},
    {0x1999BC80, 3482274.0f},
    {0x19CEDF22, 3456412.0f},
    {0x1A039CBE, 3430662.0f},
    {0x1A37F5C4, 3405030.0f},
    {0x1A6BEAAA, 3379514.0f},
    {0x1A9F7BE4, 3354123.0f},
    {0x1AD2A9EF, 3328857.0f},
    {0x1B057548, 3303718.0f},
    {0x1B37DE6E, 3278711.0f},
    {0x1B69E5E5, 3253838.0f},
    {0x1B9B8C33, 3229100.0f},
    {0x1BCCD1DF, 3204502.0f},
    {0x1BFDB775, 3180044.0f},
    {0x1C2E3D81, 3155729.0f},
    {0x1C5E6492, 3131558.0f},
    {0x1C8E2D38, 3107535.0f},
    {0x1CBD9807, 3083660.0f},
    {0x1CECA593, 3059934.0f},
    {0x1D1B5671, 3036361.0f},
    {0x1D49AB3A, 3012941.0f},
    {0x1D77A487, 2989674.0f},
    {0x1DA542F1, 2966562.0f},
    {0x1DD28713, 2943609.0f},
    {0x1DFF718C, 2920811.0f},
    {0x1E2C02F7, 2898173.0f},
    {0x1E583BF4, 2875693.0f},
    {0x1E841D21, 2853373.0f},
    {0x1EAFA71E, 2831215.0f},
    {0x1EDADA8D, 2809217.0f},
    {0x1F05B80E, 2787380.0f},
    {0x1F304042, 2765706.0f},
    {0x1F5A73CC, 2744194.0f},
    {0x1F84534E, 2722845.0f},
    {0x1FADDF6B, 2701658.0f},
    {0x1FD718C5, 2680635.0f},
    {0x20000000, 2659773.0f},
};

template <>
void Matrix33CalcCtr<float>::copy(nn::math::MTX33&, const nn::math::MTX33&);
template <>
void Matrix33CalcCtr<float>::copy(nn::math::MTX33&, const nn::math::MTX34&);
template <>
void Matrix34CalcCtr<float>::copy(nn::math::MTX34&, const nn::math::MTX34&);
template <>
void Matrix34CalcCtr<float>::copy(nn::math::MTX34&, const nn::math::MTX33&, const nn::math::VEC3&);
template <>
void Matrix34CalcCtr<float>::copy(nn::math::MTX34&, const nn::math::MTX44&);
template <>
void Matrix44CalcCtr<float>::copy(nn::math::MTX44&, const nn::math::MTX44&);
template <>
void Matrix44CalcCtr<float>::copy(nn::math::MTX44&, const nn::math::MTX34&, const nn::math::VEC4&);
template <>
void Matrix44CalcCtr<float>::copy(nn::math::MTX44&, const nn::math::MTX33&, const nn::math::VEC3&, const nn::math::VEC4&);
template <>
void Matrix22CalcCtr<float>::multiply(nn::math::MTX22&, const nn::math::MTX22&, const nn::math::MTX22&);
template <>
void Matrix33CalcCtr<float>::inverse(nn::math::MTX33&, const nn::math::MTX33&);
template <>
void Matrix33CalcCtr<float>::inverseTranspose(nn::math::MTX33&, const nn::math::MTX33&);
template <>
void Matrix33CalcCtr<float>::multiply(nn::math::MTX33&, const nn::math::MTX33&, const nn::math::MTX33&);
template <>
void Matrix33CalcCtr<float>::transposeTo(nn::math::MTX33&, const nn::math::MTX33&);
template <>
void Matrix33CalcCtr<float>::makeZero(nn::math::MTX33&);
template <>
void Matrix34CalcCtr<float>::inverse(nn::math::MTX34&, const nn::math::MTX34&);
template <>
void Matrix34CalcCtr<float>::inverseTranspose(nn::math::MTX34&, const nn::math::MTX34&);
template <>
void Matrix34CalcCtr<float>::multiply(nn::math::MTX34&, const nn::math::MTX34&, const nn::math::MTX34&);
template <>
void Matrix34CalcCtr<float>::transposeTo(nn::math::MTX34&, const nn::math::MTX34&);
template <>
void Matrix34CalcCtr<float>::makeZero(nn::math::MTX34&);
template <>
void Matrix34CalcCtr<float>::makeIdentity(nn::math::MTX34&);
template <>
void Matrix44CalcCtr<float>::multiply(nn::math::MTX44&, const nn::math::MTX44&, const nn::math::MTX44&);
template <>
void Matrix44CalcCtr<float>::transpose(nn::math::MTX44&);
template <>
void Matrix44CalcCtr<float>::transposeTo(nn::math::MTX44&, const nn::math::MTX44&);
template <>
void Matrix44CalcCtr<float>::makeZero(nn::math::MTX44&);
template <>
void Matrix44CalcCtr<float>::makeIdentity(nn::math::MTX44&);
template <>
bool QuatCalcCtr<float>::makeVectorRotation(nn::math::QUAT&, const nn::math::VEC3&, const nn::math::VEC3&);
template <>
void Vector2CalcCtr<float>::normalize(nn::math::VEC2&);
template <>
void Vector3CalcCtr<float>::add(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&);
template <>
void Vector3CalcCtr<float>::sub(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&);
template <>
void Vector3CalcCtr<float>::mul(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&);
template <>
void Vector3CalcCtr<float>::mul(nn::math::VEC3&, const nn::math::MTX34&, const nn::math::VEC3&);
template <>
void Vector3CalcCtr<float>::mul(nn::math::VEC3&, const nn::math::MTX33&, const nn::math::VEC3&);
template <>
void Vector3CalcCtr<float>::rotate(nn::math::VEC3&, const nn::math::MTX34&, const nn::math::VEC3&);
template <>
void Vector3CalcCtr<float>::div(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&);
template <>
void Vector3CalcCtr<float>::multScalar(nn::math::VEC3&, const nn::math::VEC3&, float);
template <>
void Vector3CalcCtr<float>::divScalar(nn::math::VEC3&, const nn::math::VEC3&, float);
template <>
void Vector3CalcCtr<float>::multScalarAdd(nn::math::VEC3&, float, const nn::math::VEC3&, const nn::math::VEC3&);
template <>
void Vector3CalcCtr<float>::normalize(nn::math::VEC3&);
template <>
void Vector3CalcCtr<float>::cross(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&);
template <>
void MathCtr<float>::sinCosIdx(float*, float*, u32);
template <>
float MathCtr<float>::tanIdx(u32);

// 0x0014EEA4 (name is ours)
template <>__asm 
void sead::Matrix33CalcCtr<float>::copy(nn::math::MTX33&, const nn::math::MTX33&)
{
    vldmia r1, {s0-s8}
    vstmia r0, {s0-s8}
    bx lr
}

// 0x0014EEB0 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix33CalcCtr<float>::copy(nn::math::MTX33&, const nn::math::MTX34&)
{
    vldmia r1, {s0-s11}
    vstmia r0!, {s0-s2}
    vstmia r0!, {s4-s6}
    vstmia r0!, {s8-s10}
    bx lr
}

// 0x0014EEC4 | mk7dlp:callgraph [tier C]
template <>__asm 
void sead::Matrix34CalcCtr<float>::copy(nn::math::MTX34&, const nn::math::MTX34&)
{
    vldmia r1, {s0-s11}
    vstmia r0, {s0-s11}
    bx lr
}

// 0x0014EED0 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix34CalcCtr<float>::copy(nn::math::MTX34&, const nn::math::MTX33&, const nn::math::VEC3&)
{
    vldmia r1!, {s0-s2}
    vldmia r1!, {s4-s6}
    vldmia r1!, {s8-s10}
    vldr s3, [r2]
    vldr s7, [r2, #4]
    vldr s11, [r2, #8]
    vstmia r0, {s0-s11}
    bx lr
}

// 0x0014EEF0 (name is ours)
template <>__asm 
void sead::Matrix34CalcCtr<float>::copy(nn::math::MTX34&, const nn::math::MTX44&)
{
    vldmia r1, {s0-s11}
    vstmia r0, {s0-s11}
    bx lr
}

// 0x0014EEFC (name is ours)
template <>__asm 
void sead::Matrix44CalcCtr<float>::copy(nn::math::MTX44&, const nn::math::MTX44&)
{
    vldmia r1!, {s0-s11}
    vldmia r1, {s12-s15}
    vstmia r0!, {s0-s15}
    bx lr
}

// 0x0014EF0C (name is ours)
template <>__asm 
void sead::Matrix44CalcCtr<float>::copy(nn::math::MTX44&, const nn::math::MTX34&, const nn::math::VEC4&)
{
    vldmia r1!, {s0-s11}
    vldmia r2, {s12-s15}
    vstmia r0, {s0-s15}
    bx lr
}

// 0x0014EF1C | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix44CalcCtr<float>::copy(nn::math::MTX44&, const nn::math::MTX33&, const nn::math::VEC3&, const nn::math::VEC4&)
{
    vldmia r1!, {s0-s2}
    vldmia r1!, {s4-s6}
    vldmia r1!, {s8-s10}
    vldr s3, [r2]
    vldr s7, [r2, #4]
    vldr s11, [r2, #8]
    vldmia r3, {s12-s15}
    vstmia r0, {s0-s15}
    bx lr
}

// 0x0014EF40 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix22CalcCtr<float>::multiply(nn::math::MTX22&, const nn::math::MTX22&, const nn::math::MTX22&)
{
    vldmia r1, {s0-s3}
    vldmia r2!, {s4-s5}
    vmul.f32 s8, s0, s4
    vmul.f32 s9, s0, s5
    vmul.f32 s10, s2, s4
    vmul.f32 s11, s2, s5
    vldmia r2, {s6-s7}
    vmla.f32 s8, s1, s6
    vmla.f32 s9, s1, s7
    vmla.f32 s10, s3, s6
    vmla.f32 s11, s3, s7
    vstmia r0, {s8-s11}
    bx lr
}

// 0x0014EF74 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix33CalcCtr<float>::inverse(nn::math::MTX33&, const nn::math::MTX33&)
{
    vldmia r1, {s0-s8}
    vmul.f32 s10, s0, s4
    vmul.f32 s11, s1, s5
    vmul.f32 s12, s2, s3
    vmul.f32 s13, s6, s4
    vmul.f32 s14, s3, s1
    vmul.f32 s15, s0, s7
    vmul.f32 s10, s10, s8
    vmul.f32 s11, s11, s6
    vmul.f32 s12, s12, s7
    vmls.f32 s10, s13, s2
    vmls.f32 s11, s14, s8
    vmls.f32 s12, s15, s5
    vadd.f32 s10, s10, s11
    vldr s15, L_14ef74_3f800000
    vadd.f32 s10, s10, s12
    vmov r2, s10
    cmp r2, #-2147483648
    cmpne r2, #0
    bne L_14eff0
    vmov.f32 s0, s15
    vldr s1, L_14ef74_0
    vldr s2, L_14ef74_0
    vldr s3, L_14ef74_0
    vmov.f32 s4, s15
    vldr s5, L_14ef74_0
    vldr s6, L_14ef74_0
    vldr s7, L_14ef74_0
    vmov.f32 s8, s15
    vstmia r0, {s0-s8}
    bx lr
L_14eff0
    vpush {d8-d11}
    vdiv.f32 s15, s15, s10
    vmul.f32 s16, s4, s8
    vmul.f32 s17, s1, s8
    vmul.f32 s18, s1, s5
    vmul.f32 s19, s3, s8
    vmul.f32 s20, s0, s8
    vmul.f32 s21, s0, s5
    vmul.f32 s9, s3, s7
    vmul.f32 s10, s0, s7
    vmul.f32 s11, s0, s4
    vmls.f32 s16, s7, s5
    vmls.f32 s17, s7, s2
    vmls.f32 s18, s4, s2
    vmls.f32 s19, s6, s5
    vmls.f32 s20, s6, s2
    vmls.f32 s21, s3, s2
    vmls.f32 s9, s6, s4
    vmls.f32 s10, s6, s1
    vmls.f32 s11, s3, s1
    vmul.f32 s0, s16, s15
    vnmul.f32 s1, s17, s15
    vmul.f32 s2, s18, s15
    vnmul.f32 s3, s19, s15
    vmul.f32 s4, s20, s15
    vnmul.f32 s5, s21, s15
    vmul.f32 s6, s9, s15
    vnmul.f32 s7, s10, s15
    vmul.f32 s8, s11, s15
    vpop {d8-d11}
    vstmia r0, {s0-s8}
    bx lr
L_14ef74_3f800000
    DCD 0x3f800000
L_14ef74_0
    DCD 0x00000000
}

// 0x0014F078 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix33CalcCtr<float>::inverseTranspose(nn::math::MTX33&, const nn::math::MTX33&)
{
    vldmia r1, {s0-s8}
    vmul.f32 s10, s0, s4
    vmul.f32 s11, s1, s5
    vmul.f32 s12, s2, s3
    vmul.f32 s13, s6, s4
    vmul.f32 s14, s3, s1
    vmul.f32 s15, s0, s7
    vmul.f32 s10, s10, s8
    vmul.f32 s11, s11, s6
    vmul.f32 s12, s12, s7
    vmls.f32 s10, s13, s2
    vmls.f32 s11, s14, s8
    vmls.f32 s12, s15, s5
    vadd.f32 s10, s10, s11
    vldr s15, L_14f078_3f800000
    vadd.f32 s10, s10, s12
    vmov r2, s10
    cmp r2, #-2147483648
    cmpne r2, #0
    bne L_14f0f4
    vmov.f32 s0, s15
    vldr s1, L_14f078_0
    vldr s2, L_14f078_0
    vldr s3, L_14f078_0
    vmov.f32 s4, s15
    vldr s5, L_14f078_0
    vldr s6, L_14f078_0
    vldr s7, L_14f078_0
    vmov.f32 s8, s15
    vstmia r0, {s0-s8}
    bx lr
L_14f0f4
    vpush {d8-d11}
    vdiv.f32 s15, s15, s10
    vmul.f32 s16, s4, s8
    vmul.f32 s17, s3, s8
    vmul.f32 s18, s3, s7
    vmul.f32 s19, s1, s8
    vmul.f32 s20, s0, s8
    vmul.f32 s21, s0, s7
    vmul.f32 s9, s1, s5
    vmul.f32 s10, s0, s5
    vmul.f32 s11, s0, s4
    vmls.f32 s16, s7, s5
    vmls.f32 s17, s6, s5
    vmls.f32 s18, s6, s4
    vmls.f32 s19, s7, s2
    vmls.f32 s20, s6, s2
    vmls.f32 s21, s6, s1
    vmls.f32 s9, s4, s2
    vmls.f32 s10, s3, s2
    vmls.f32 s11, s3, s1
    vmul.f32 s0, s16, s15
    vnmul.f32 s1, s17, s15
    vmul.f32 s2, s18, s15
    vnmul.f32 s3, s19, s15
    vmul.f32 s4, s20, s15
    vnmul.f32 s5, s21, s15
    vmul.f32 s6, s9, s15
    vnmul.f32 s7, s10, s15
    vmul.f32 s8, s11, s15
    vpop {d8-d11}
    vstmia r0, {s0-s8}
    bx lr
L_14f078_3f800000
    DCD 0x3f800000
L_14f078_0
    DCD 0x00000000
}

// 0x0014F174 (name is ours)
template <>__asm 
void sead::Matrix33CalcCtr<float>::multiply(nn::math::MTX33&, const nn::math::MTX33&, const nn::math::MTX33&)
{
    vpush {d8}
    vldmia r2!, {s10-s15}
    vldr s16, [r1]
    vldr s17, [r1, #12]
    vmul.f32 s0, s10, s16
    vmul.f32 s1, s11, s16
    vmul.f32 s2, s12, s16
    vldr s16, [r1, #24]
    vmul.f32 s3, s10, s17
    vmul.f32 s4, s11, s17
    vmul.f32 s5, s12, s17
    vldr s17, [r1, #4]
    vmul.f32 s6, s10, s16
    vmul.f32 s7, s11, s16
    vmul.f32 s8, s12, s16
    vldr s16, [r1, #16]
    vldmia r2, {s10-s12}
    vmla.f32 s0, s13, s17
    vmla.f32 s1, s14, s17
    vmla.f32 s2, s15, s17
    vldr s17, [r1, #28]
    vmla.f32 s3, s13, s16
    vmla.f32 s4, s14, s16
    vmla.f32 s5, s15, s16
    vldr s16, [r1, #8]
    vmla.f32 s6, s13, s17
    vmla.f32 s7, s14, s17
    vmla.f32 s8, s15, s17
    vldr s17, [r1, #20]
    vmla.f32 s0, s10, s16
    vmla.f32 s1, s11, s16
    vmla.f32 s2, s12, s16
    vldr s16, [r1, #32]
    vmla.f32 s3, s10, s17
    vmla.f32 s4, s11, s17
    vmla.f32 s5, s12, s17
    vmla.f32 s6, s10, s16
    vmla.f32 s7, s11, s16
    vmla.f32 s8, s12, s16
    vpop {d8}
    vstmia r0, {s0-s8}
    bx lr
}

// 0x0014F21C | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix33CalcCtr<float>::transposeTo(nn::math::MTX33&, const nn::math::MTX33&)
{
    vldmia r1, {s0-s8}
    vstr s0, [r0]
    vstr s1, [r0, #12]
    vstr s2, [r0, #24]
    vstr s3, [r0, #4]
    vstr s4, [r0, #16]
    vstr s5, [r0, #28]
    vstr s6, [r0, #8]
    vstr s7, [r0, #20]
    vstr s8, [r0, #32]
    bx lr
}

// 0x0014F248 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix33CalcCtr<float>::makeZero(nn::math::MTX33&)
{
    mov r1, #0
    mov r2, #0
    mov r3, #0
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stm r0, {r1, r2, r3}
    bx lr
}

// 0x0014F264 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix34CalcCtr<float>::inverse(nn::math::MTX34&, const nn::math::MTX34&)
{
    vldmia r1, {s0-s2}
    add r1, r1, #16
    vldmia r1, {s3-s5}
    add r1, r1, #16
    vldmia r1, {s6-s8}
    vmul.f32 s10, s0, s4
    vmul.f32 s11, s1, s5
    vmul.f32 s12, s2, s3
    vmul.f32 s13, s6, s4
    vmul.f32 s14, s3, s1
    vmul.f32 s15, s0, s7
    vmul.f32 s10, s10, s8
    vmul.f32 s11, s11, s6
    vmul.f32 s12, s12, s7
    vmls.f32 s10, s13, s2
    vmls.f32 s11, s14, s8
    vmls.f32 s12, s15, s5
    vadd.f32 s10, s10, s11
    vldr s15, L_14f264_3f800000
    vadd.f32 s10, s10, s12
    vmov r2, s10
    cmp r2, #-2147483648
    cmpne r2, #0
    bne L_14f2fc
    vmov.f32 s0, s15
    vldr s1, L_14f264_0
    vldr s2, L_14f264_0
    vldr s3, L_14f264_0
    vldr s4, L_14f264_0
    vmov.f32 s5, s15
    vldr s6, L_14f264_0
    vldr s7, L_14f264_0
    vldr s8, L_14f264_0
    vldr s9, L_14f264_0
    vmov.f32 s10, s15
    vldr s11, L_14f264_0
    vstmia r0, {s0-s11}
    bx lr
L_14f2fc
    vpush {d8-d12}
    vdiv.f32 s15, s15, s10
    vmul.f32 s16, s4, s8
    vmul.f32 s17, s1, s8
    vmul.f32 s18, s1, s5
    vmul.f32 s19, s3, s8
    vmul.f32 s20, s0, s8
    vmul.f32 s21, s0, s5
    vmul.f32 s22, s3, s7
    vmul.f32 s23, s0, s7
    vmul.f32 s24, s0, s4
    vmls.f32 s16, s7, s5
    vmls.f32 s17, s7, s2
    vmls.f32 s18, s4, s2
    vmls.f32 s19, s6, s5
    vmls.f32 s20, s6, s2
    vmls.f32 s21, s3, s2
    vmls.f32 s22, s6, s4
    vmls.f32 s23, s6, s1
    vmls.f32 s24, s3, s1
    vmul.f32 s0, s16, s15
    vnmul.f32 s1, s17, s15
    vmul.f32 s2, s18, s15
    vnmul.f32 s4, s19, s15
    vmul.f32 s5, s20, s15
    vnmul.f32 s6, s21, s15
    vmul.f32 s8, s22, s15
    vldr s12, [r1, #-20]
    vnmul.f32 s9, s23, s15
    vmul.f32 s10, s24, s15
    vnmul.f32 s3, s0, s12
    vldr s13, [r1, #-4]
    vnmul.f32 s7, s4, s12
    vnmul.f32 s11, s8, s12
    vmls.f32 s3, s1, s13
    vldr s14, [r1, #12]
    vmls.f32 s7, s5, s13
    vmls.f32 s11, s9, s13
    vmls.f32 s3, s2, s14
    vmls.f32 s7, s6, s14
    vmls.f32 s11, s10, s14
    vpop {d8-d12}
    vstmia r0, {s0-s11}
    bx lr
L_14f264_3f800000
    DCD 0x3f800000
L_14f264_0
    DCD 0x00000000
}

// 0x0014F3AC | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix34CalcCtr<float>::inverseTranspose(nn::math::MTX34&, const nn::math::MTX34&)
{
    vldmia r1, {s0-s2}
    add r1, r1, #16
    vldmia r1, {s3-s5}
    add r1, r1, #16
    vldmia r1, {s6-s8}
    vmul.f32 s10, s0, s4
    vmul.f32 s11, s1, s5
    vmul.f32 s12, s2, s3
    vmul.f32 s13, s6, s4
    vmul.f32 s14, s3, s1
    vmul.f32 s15, s0, s7
    vmul.f32 s10, s10, s8
    vmul.f32 s11, s11, s6
    vmul.f32 s12, s12, s7
    vmls.f32 s10, s13, s2
    vmls.f32 s11, s14, s8
    vmls.f32 s12, s15, s5
    vadd.f32 s10, s10, s11
    vldr s15, L_14f3ac_3f800000
    vadd.f32 s10, s10, s12
    vmov r2, s10
    cmp r2, #-2147483648
    cmpne r2, #0
    bne L_14f444
    vmov.f32 s0, s15
    vldr s1, L_14f3ac_0
    vldr s2, L_14f3ac_0
    vldr s3, L_14f3ac_0
    vldr s4, L_14f3ac_0
    vmov.f32 s5, s15
    vldr s6, L_14f3ac_0
    vldr s7, L_14f3ac_0
    vldr s8, L_14f3ac_0
    vldr s9, L_14f3ac_0
    vmov.f32 s10, s15
    vldr s11, L_14f3ac_0
    vstmia r0, {s0-s11}
    bx lr
L_14f444
    vpush {d8-d12}
    vdiv.f32 s15, s15, s10
    vmul.f32 s16, s4, s8
    vmul.f32 s17, s3, s8
    vmul.f32 s18, s3, s7
    vmul.f32 s19, s1, s8
    vmul.f32 s20, s0, s8
    vmul.f32 s21, s0, s7
    vmul.f32 s22, s1, s5
    vmul.f32 s23, s0, s5
    vmul.f32 s24, s0, s4
    vmls.f32 s16, s7, s5
    vmls.f32 s17, s6, s5
    vmls.f32 s18, s6, s4
    vmls.f32 s19, s7, s2
    vmls.f32 s20, s6, s2
    vmls.f32 s21, s6, s1
    vmls.f32 s22, s4, s2
    vmls.f32 s23, s3, s2
    vmls.f32 s24, s3, s1
    vmul.f32 s0, s16, s15
    vnmul.f32 s1, s17, s15
    vmul.f32 s2, s18, s15
    vnmul.f32 s4, s19, s15
    vmul.f32 s5, s20, s15
    vnmul.f32 s6, s21, s15
    vmul.f32 s8, s22, s15
    vnmul.f32 s9, s23, s15
    vmul.f32 s10, s24, s15
    vldr s3, L_14f3ac_0
    vldr s7, L_14f3ac_0
    vldr s11, L_14f3ac_0
    vpop {d8-d12}
    vstmia r0, {s0-s11}
    bx lr
L_14f3ac_3f800000
    DCD 0x3f800000
L_14f3ac_0
    DCD 0x00000000
}

// 0x0014F4D4 | mk7dlp:callseq-callee [tier C]
template <>__asm 
void sead::Matrix34CalcCtr<float>::multiply(nn::math::MTX34&, const nn::math::MTX34&, const nn::math::MTX34&)
{
    vpush {d8-d10}
    vldr s3, [r1, #12]
    vldr s7, [r1, #28]
    vldr s11, [r1, #44]
    vldmia r2!, {s12-s15}
    vldr s20, [r1]
    vldr s21, [r1, #16]
    vmul.f32 s0, s12, s20
    vmul.f32 s1, s13, s20
    vmul.f32 s2, s14, s20
    vmla.f32 s3, s15, s20
    vldr s20, [r1, #32]
    vmul.f32 s4, s12, s21
    vmul.f32 s5, s13, s21
    vmul.f32 s6, s14, s21
    vmla.f32 s7, s15, s21
    vldmia r2!, {s16-s19}
    vldr s21, [r1, #4]
    vmul.f32 s8, s12, s20
    vmul.f32 s9, s13, s20
    vmul.f32 s10, s14, s20
    vmla.f32 s11, s15, s20
    vldmia r2, {s12-s15}
    vldr s20, [r1, #20]
    vmla.f32 s0, s16, s21
    vmla.f32 s1, s17, s21
    vmla.f32 s2, s18, s21
    vmla.f32 s3, s19, s21
    vldr s21, [r1, #36]
    vmla.f32 s4, s16, s20
    vmla.f32 s5, s17, s20
    vmla.f32 s6, s18, s20
    vmla.f32 s7, s19, s20
    vldr s20, [r1, #8]
    vmla.f32 s8, s16, s21
    vmla.f32 s9, s17, s21
    vmla.f32 s10, s18, s21
    vmla.f32 s11, s19, s21
    vldr s21, [r1, #24]
    vmla.f32 s0, s12, s20
    vmla.f32 s1, s13, s20
    vmla.f32 s2, s14, s20
    vmla.f32 s3, s15, s20
    vldr s20, [r1, #40]
    vmla.f32 s4, s12, s21
    vmla.f32 s5, s13, s21
    vmla.f32 s6, s14, s21
    vmla.f32 s7, s15, s21
    vmla.f32 s8, s12, s20
    vmla.f32 s9, s13, s20
    vmla.f32 s10, s14, s20
    vmla.f32 s11, s15, s20
    vpop {d8-d10}
    mov r1, r0
    vstmia r1!, {s0-s3}
    vstmia r1, {s4-s11}
    bx lr
}

// 0x0014F5B8 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix34CalcCtr<float>::transposeTo(nn::math::MTX34&, const nn::math::MTX34&)
{
    vldmia r1, {s0-s10}
    vldr s11, L_14f5b8_0
    vstr s0, [r0]
    vstr s1, [r0, #16]
    vstr s2, [r0, #32]
    vstr s11, [r0, #12]
    vstr s4, [r0, #4]
    vstr s5, [r0, #20]
    vstr s6, [r0, #36]
    vstr s11, [r0, #28]
    vstr s8, [r0, #8]
    vstr s9, [r0, #24]
    vstr s10, [r0, #40]
    vstr s11, [r0, #44]
    bx lr
L_14f5b8_0
    DCD 0x00000000
}

// 0x0014F5F4 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix34CalcCtr<float>::makeZero(nn::math::MTX34&)
{
    mov r1, #0
    mov r2, #0
    mov r3, #0
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stm r0, {r1, r2, r3}
    bx lr
}

// 0x0014F614 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix34CalcCtr<float>::makeIdentity(nn::math::MTX34&)
{
    mov r1, #1065353216
    mov r2, #0
    mov r3, #0
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r2}
    bx lr
}

// 0x0014F638 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix44CalcCtr<float>::multiply(nn::math::MTX44&, const nn::math::MTX44&, const nn::math::MTX44&)
{
    vpush {d8-d15}
    vldmia r2, {s8-s23}
    vldmia r1!, {s0-s7}
    vmul.f32 s24, s8, s0
    vmul.f32 s25, s9, s0
    vmul.f32 s26, s10, s0
    vmul.f32 s27, s11, s0
    vmul.f32 s28, s8, s4
    vmul.f32 s29, s9, s4
    vmul.f32 s30, s10, s4
    vmul.f32 s31, s11, s4
    vmla.f32 s24, s12, s1
    vmla.f32 s25, s13, s1
    vmla.f32 s26, s14, s1
    vmla.f32 s27, s15, s1
    vmla.f32 s28, s12, s5
    vmla.f32 s29, s13, s5
    vmla.f32 s30, s14, s5
    vmla.f32 s31, s15, s5
    vmla.f32 s24, s16, s2
    vmla.f32 s25, s17, s2
    vmla.f32 s26, s18, s2
    vmla.f32 s27, s19, s2
    vmla.f32 s28, s16, s6
    vmla.f32 s29, s17, s6
    vmla.f32 s30, s18, s6
    vmla.f32 s31, s19, s6
    vmla.f32 s24, s20, s3
    vmla.f32 s25, s21, s3
    vmla.f32 s26, s22, s3
    vmla.f32 s27, s23, s3
    vmla.f32 s28, s20, s7
    vmla.f32 s29, s21, s7
    vmla.f32 s30, s22, s7
    vmla.f32 s31, s23, s7
    vldmia r1!, {s0-s7}
    vstmia r0!, {s24-s27}
    vstmia r0!, {s28-s31}
    vmul.f32 s24, s8, s0
    vmul.f32 s25, s9, s0
    vmul.f32 s26, s10, s0
    vmul.f32 s27, s11, s0
    vmul.f32 s28, s8, s4
    vmul.f32 s29, s9, s4
    vmul.f32 s30, s10, s4
    vmul.f32 s31, s11, s4
    vmla.f32 s24, s12, s1
    vmla.f32 s25, s13, s1
    vmla.f32 s26, s14, s1
    vmla.f32 s27, s15, s1
    vmla.f32 s28, s12, s5
    vmla.f32 s29, s13, s5
    vmla.f32 s30, s14, s5
    vmla.f32 s31, s15, s5
    vmla.f32 s24, s16, s2
    vmla.f32 s25, s17, s2
    vmla.f32 s26, s18, s2
    vmla.f32 s27, s19, s2
    vmla.f32 s28, s16, s6
    vmla.f32 s29, s17, s6
    vmla.f32 s30, s18, s6
    vmla.f32 s31, s19, s6
    vmla.f32 s24, s20, s3
    vmla.f32 s25, s21, s3
    vmla.f32 s26, s22, s3
    vmla.f32 s27, s23, s3
    vmla.f32 s28, s20, s7
    vmla.f32 s29, s21, s7
    vmla.f32 s30, s22, s7
    vmla.f32 s31, s23, s7
    vpop {d8-d11}
    vstmia r0!, {s24-s27}
    vpop {d12-d13}
    vstmia r0, {s28-s31}
    vpop {d14-d15}
    bx lr
}

// 0x0014F768 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix44CalcCtr<float>::transpose(nn::math::MTX44&)
{
    vldmia r0, {s0-s14}
    vstr s1, [r0, #16]
    vstr s2, [r0, #32]
    vstr s3, [r0, #48]
    vstr s4, [r0, #4]
    vstr s6, [r0, #36]
    vstr s7, [r0, #52]
    vstr s8, [r0, #8]
    vstr s9, [r0, #24]
    vstr s11, [r0, #56]
    vstr s12, [r0, #12]
    vstr s13, [r0, #28]
    vstr s14, [r0, #44]
    bx lr
}

// 0x0014F7A0 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix44CalcCtr<float>::transposeTo(nn::math::MTX44&, const nn::math::MTX44&)
{
    vldmia r1!, {s0-s11}
    vldmia r1, {s12-s15}
    vstr s0, [r0]
    vstr s1, [r0, #16]
    vstr s2, [r0, #32]
    vstr s3, [r0, #48]
    vstr s4, [r0, #4]
    vstr s5, [r0, #20]
    vstr s6, [r0, #36]
    vstr s7, [r0, #52]
    vstr s8, [r0, #8]
    vstr s9, [r0, #24]
    vstr s10, [r0, #40]
    vstr s11, [r0, #56]
    vstr s12, [r0, #12]
    vstr s13, [r0, #28]
    vstr s14, [r0, #44]
    vstr s15, [r0, #60]
    bx lr
}

// 0x0014F7EC | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix44CalcCtr<float>::makeZero(nn::math::MTX44&)
{
    mov r1, #0
    mov r2, #0
    mov r3, #0
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    str r1, [r0]
    bx lr
}

// 0x0014F814 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Matrix44CalcCtr<float>::makeIdentity(nn::math::MTX44&)
{
    mov r1, #1065353216
    mov r2, #0
    mov r3, #0
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r2, r3}
    str r1, [r0]
    bx lr
}

// 0x0014F840 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
bool sead::QuatCalcCtr<float>::makeVectorRotation(nn::math::QUAT&, const nn::math::VEC3&, const nn::math::VEC3&)
{
    vldr s9, L_14f840_3f800000
    vldmia r1!, {s0}
    vldmia r2!, {s3}
    vmla.f32 s9, s0, s3
    vldmia r1, {s1-s2}
    vldmia r2, {s4-s5}
    vmla.f32 s9, s1, s4
    vmul.f32 s6, s1, s5
    vmul.f32 s7, s2, s3
    vmul.f32 s8, s0, s4
    vmla.f32 s9, s2, s5
    vldr s10, L_14f840_34000000
    vmls.f32 s6, s2, s4
    vmls.f32 s7, s0, s5
    vmls.f32 s8, s1, s3
    vcmpe.f32 s10, s9
    vmrs APSR_nzcv, fpscr
    ldrge r1, L_14f840_14f8d0
    vldmiage r1, {s0-s3}
    vstmiage r0, {s0-s3}
    movge r0, #0
    bxge lr
    vldr s10, L_14f840_40000000
    vmul.f32 s9, s9, s10
    vsqrt.f32 s9, s9
    vldr s10, L_14f840_3f800000
    vldr s15, L_14f840_3f000000
    vdiv.f32 s10, s10, s9
    vmul.f32 s14, s9, s15
    vmul.f32 s11, s6, s10
    vmul.f32 s12, s7, s10
    vmul.f32 s13, s8, s10
    vstmia r0, {s11-s14}
    mov r0, #1
    bx lr
L_14f840_identity
    DCD 0x00000000, 0x00000000, 0x00000000
L_14f840_3f800000
    DCD 0x3f800000
L_14f840_34000000
    DCD 0x34000000
L_14f840_14f8d0
    DCD L_14f840_identity
L_14f840_40000000
    DCD 0x40000000
L_14f840_3f000000
    DCD 0x3f000000
}

// 0x0014F8EC | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Vector2CalcCtr<float>::normalize(nn::math::VEC2&)
{
    vldmia r0, {s2-s3}
    vmul.f32 s6, s2, s2
    vmla.f32 s6, s3, s3
    vsqrt.f32 s0, s6
    vldr s1, L_14f8ec_0
    vcmpe.f32 s0, s1
    vmrs APSR_nzcv, fpscr
    bxle lr
    vldr s6, L_14f8ec_3f800000
    vdiv.f32 s6, s6, s0
    vmul.f32 s4, s2, s6
    vmul.f32 s5, s3, s6
    vstmia r0, {s4-s5}
    bx lr
L_14f8ec_0
    DCD 0x00000000
L_14f8ec_3f800000
    DCD 0x3f800000
}

// 0x0014F92C | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Vector3CalcCtr<float>::add(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&)
{
    vldmia r1, {s0-s2}
    vldmia r2, {s3-s5}
    vadd.f32 s6, s0, s3
    vadd.f32 s7, s1, s4
    vadd.f32 s8, s2, s5
    vstmia r0, {s6-s8}
    bx lr
}

// 0x0014F948 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Vector3CalcCtr<float>::sub(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&)
{
    vldmia r1, {s0-s2}
    vldmia r2, {s3-s5}
    vsub.f32 s6, s0, s3
    vsub.f32 s7, s1, s4
    vsub.f32 s8, s2, s5
    vstmia r0, {s6-s8}
    bx lr
}

// 0x0014F964 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Vector3CalcCtr<float>::mul(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&)
{
    vldmia r1, {s0-s2}
    vldmia r2, {s3-s5}
    vmul.f32 s6, s0, s3
    vmul.f32 s7, s1, s4
    vmul.f32 s8, s2, s5
    vstmia r0, {s6-s8}
    bx lr
}

// 0x0014F980 | mk7dlp:callgraph [tier C]
template <>__asm 
void sead::Vector3CalcCtr<float>::mul(nn::math::VEC3&, const nn::math::MTX34&, const nn::math::VEC3&)
{
    vldmia r1, {s0-s11}
    vldmia r2, {s12-s14}
    vmla.f32 s3, s0, s12
    vmla.f32 s7, s4, s12
    vmla.f32 s11, s8, s12
    vmla.f32 s3, s1, s13
    vmla.f32 s7, s5, s13
    vmla.f32 s11, s9, s13
    vmla.f32 s3, s2, s14
    vmla.f32 s7, s6, s14
    vmla.f32 s11, s10, s14
    vstr s3, [r0]
    vstr s7, [r0, #4]
    vstr s11, [r0, #8]
    bx lr
}

// 0x0014F9BC (name is ours)
template <>__asm 
void sead::Vector3CalcCtr<float>::mul(nn::math::VEC3&, const nn::math::MTX33&, const nn::math::VEC3&)
{
    vldmia r1, {s0-s8}
    vldmia r2, {s9-s11}
    vmul.f32 s12, s0, s9
    vmul.f32 s13, s3, s9
    vmul.f32 s14, s6, s9
    vmla.f32 s12, s1, s10
    vmla.f32 s13, s4, s10
    vmla.f32 s14, s7, s10
    vmla.f32 s12, s2, s11
    vmla.f32 s13, s5, s11
    vmla.f32 s14, s8, s11
    vstmia r0, {s12-s14}
    bx lr
}

// 0x0014F9F0 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Vector3CalcCtr<float>::rotate(nn::math::VEC3&, const nn::math::MTX34&, const nn::math::VEC3&)
{
    vldmia r1, {s0-s11}
    vldr s3, [r2]
    vldr s7, [r2, #4]
    vldr s11, [r2, #8]
    vmul.f32 s12, s0, s3
    vmul.f32 s13, s4, s3
    vmul.f32 s14, s8, s3
    vmla.f32 s12, s1, s7
    vmla.f32 s13, s5, s7
    vmla.f32 s14, s9, s7
    vmla.f32 s12, s2, s11
    vmla.f32 s13, s6, s11
    vmla.f32 s14, s10, s11
    vstmia r0, {s12-s14}
    bx lr
}

// 0x0014FA2C | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Vector3CalcCtr<float>::div(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&)
{
    vldmia r1, {s0-s2}
    vldmia r2, {s3-s5}
    vdiv.f32 s6, s0, s3
    vdiv.f32 s7, s1, s4
    vdiv.f32 s8, s2, s5
    vstmia r0, {s6-s8}
    bx lr
}

// 0x0014FA48 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Vector3CalcCtr<float>::multScalar(nn::math::VEC3&, const nn::math::VEC3&, float)
{
    vldmia r1, {s1-s3}
    vmul.f32 s4, s1, s0
    vmul.f32 s5, s2, s0
    vmul.f32 s6, s3, s0
    vstmia r0, {s4-s6}
    bx lr
}

// 0x0014FA60 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Vector3CalcCtr<float>::divScalar(nn::math::VEC3&, const nn::math::VEC3&, float)
{
    vldr s1, L_14fa60_3f800000
    vdiv.f32 s2, s1, s0
    vldmia r1, {s3-s5}
    vmul.f32 s6, s3, s2
    vmul.f32 s7, s4, s2
    vmul.f32 s8, s5, s2
    vstmia r0, {s6-s8}
    bx lr
L_14fa60_3f800000
    DCD 0x3f800000
}

// 0x0014FA84 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Vector3CalcCtr<float>::multScalarAdd(nn::math::VEC3&, float, const nn::math::VEC3&, const nn::math::VEC3&)
{
    vldmia r1, {s1-s3}
    vldmia r2, {s4-s6}
    vmla.f32 s4, s1, s0
    vmla.f32 s5, s2, s0
    vmla.f32 s6, s3, s0
    vstmia r0, {s4-s6}
    bx lr
}

// 0x0014FAA0 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Vector3CalcCtr<float>::normalize(nn::math::VEC3&)
{
    vldmia r0, {s2-s4}
    vmul.f32 s7, s2, s2
    vmla.f32 s7, s3, s3
    vmla.f32 s7, s4, s4
    vsqrt.f32 s0, s7
    vldr s1, L_14faa0_0
    vcmpe.f32 s0, s1
    vmrs APSR_nzcv, fpscr
    bxle lr
    vldr s7, L_14faa0_3f800000
    vdiv.f32 s6, s7, s0
    vmul.f32 s8, s2, s6
    vmul.f32 s9, s3, s6
    vmul.f32 s10, s4, s6
    vstmia r0, {s8-s10}
    bx lr
L_14faa0_0
    DCD 0x00000000
L_14faa0_3f800000
    DCD 0x3f800000
}

// 0x0014FAE8 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::Vector3CalcCtr<float>::cross(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&)
{
    vldmia r1, {s0-s2}
    vldmia r2, {s3-s5}
    vmul.f32 s6, s1, s5
    vmul.f32 s7, s2, s3
    vmul.f32 s8, s0, s4
    vmls.f32 s6, s2, s4
    vmls.f32 s7, s0, s5
    vmls.f32 s8, s1, s3
    vstmia r0, {s6-s8}
    bx lr
}

// 0x0014FB10 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
void sead::MathCtr<float>::sinCosIdx(float*, float*, u32)
{
    bic r3, r2, #-16777216
    vmov s4, r3
    lsr r3, r2, #24
    ldr r2, L_14fb10_8c9af4
    vcvt.f32.u32 s4, s4
    add r2, r2, r3, lsl #4
    vldr s5, L_14fb10_33800000
    vmul.f32 s6, s4, s5
    vldmia r2, {s0-s3}
    vmla.f32 s0, s1, s6
    vmla.f32 s2, s3, s6
    vstr s0, [r0]
    vstr s2, [r1]
    bx lr
L_14fb10_8c9af4
    DCD _ZN4sead17s_MathSinCosTableE
L_14fb10_33800000
    DCD 0x33800000
}

// 0x0014FB50 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
template <>__asm 
float sead::MathCtr<float>::tanIdx(u32)
{
    bic r1, r0, #-16777216
    vmov s4, r1
    lsr r1, r0, #24
    ldr r0, L_14fb50_8c9af4
    vcvt.f32.u32 s4, s4
    add r0, r0, r1, lsl #4
    vldr s5, L_14fb50_33800000
    vmul.f32 s6, s4, s5
    vldmia r0, {s0-s3}
    vmla.f32 s0, s1, s6
    vmla.f32 s2, s3, s6
    vdiv.f32 s0, s0, s2
    bx lr
L_14fb50_8c9af4
    DCD _ZN4sead17s_MathSinCosTableE
L_14fb50_33800000
    DCD 0x33800000
}

} // namespace sead
