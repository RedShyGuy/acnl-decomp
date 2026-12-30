#pragma once

#include "decomp.h"
#include "g3d/dMaterialAnim.h"
#include "g3d/dResourceLoader.h"
#include "g3d/dSkeletalAnim.h"
#include "g3d/dSkeletalModel.h"
#include "Item/dResLoader.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "ssys/ma/dHeapAllocator.h"
#include "Utl/dUtlBase.h"

struct SvMyDesign;

// The 3D model of the design editor (BsMenuEdit): the design on a dress, a shirt or a hat on the mannequin stand
// (pro designs; the Able Sisters only), or a normal design on a shirt, the cone cap, the umbrella and the easel (SetView),
// or a special design on the design sign of the town. The models show the textures of the design through their
// material "cloth"; the parts of the pro designs are marked with the textures of MyDesignEditMask.bcres. Class name
// from the RTTI, all other names are ours.
// RTTI 19BsMyDesignEditModel @ 0x008CC9AC
// vtable 0x008F4EEC (vptr 0x008F4EF4), offset_to_top 0, 22 entries
class BsMyDesignEditModel : public ::UtlBase<Base>
{
public:
    // the models (m_Mode): the pro designs by their pattern type, then the normal ones
    enum Mode
    {
        MODE_DRESS_LONG = 0,     // mq_tops_onpL
        MODE_DRESS_SHORT = 1,    // mq_tops_onpH
        MODE_DRESS_NONE = 2,     // mq_tops_onpN
        MODE_SHIRT_LONG = 3,     // mq_tops_shtL
        MODE_SHIRT_SHORT = 4,    // mq_tops_shtH
        MODE_SHIRT_NONE = 5,     // mq_tops_shtN
        MODE_CAP_HORN = 6,       // myd_cap_horn
        MODE_CAP_SPHERE = 7,     // myd_cap_sphere
        MODE_UMBRELLA = 8,       // myd_umb
        MODE_EASEL = 9,          // myd_easel
        MODE_SIGNBOARD = 10,     // fobj_myd_signboard (special designs)
        MODE_SHIRT = 11,         // mq_tops_shtH_nml (normal designs)
        MODE_CAP_CONE = 12,      // myd_cap_cone
        MODE_NONE = 13,          // nothing is drawn
        MODEL_NUM = 13,
    };
    // the tops with the part animations of the mask file
    static const s32 TOPS_NUM = 6;

    BsMyDesignEditModel(); // 0x002F5B94 (name after the RTTI)
    // 0x002F5CF0 (deleting dtor)
    virtual ~BsMyDesignEditModel(); // 0x002F5DF8 slot 0x00
    oml::framework::Result Calc(); // 0x002F56D4 slot 0x24
    oml::framework::Result Draw(); // 0x002F5428 slot 0x30
    bool StartInitialize(); // 0x002F4DA4 slot 0x40
    oml::framework::Result UpdateInitialize(); // 0x002F4764 slot 0x44
    bool EndInitialize(); // 0x002F3AC4 slot 0x48
    bool StartFinalize(); // 0x002F5064 slot 0x4C
    oml::framework::Result UpdateFinalize(); // 0x002F505C slot 0x50
    bool EndFinalize(); // 0x002F4F18 slot 0x54

    // (called by the pro design button of the editor) the base texture of the model again / the part animation plays /
    // the mask of the part (0..3) of the current pro design
    void ResetPartMask(); // 0x002F4E90
    void PlayPartAnim(); // 0x002F507C
    void ShowPartMask(u8 part); // 0x002F50C8
    // (called by the design editor) the model of a normal design: 0 shirt, 1 cone cap, 2 umbrella, 3 easel / the design
    // of the model (with isBouncing the model bounces once) / the model leaves (MODE_NONE; its code lies in the item code)
    void SetView(u8 view); // 0x002F4724
    void SetDesign(const SvMyDesign* design, bool isBouncing); // 0x002F56DC
    void Func53761C(); // 0x0053761C

private:
    // the texture of the material "cloth": the texture "myd_edit_base" / "cloth"
    void SetEditBaseTexture(g3d::ResourceLoader* loader, void* texture); // 0x002F52F8
    void SetClothTexture(g3d::ResourceLoader* loader, void* texture); // 0x002F5398
    // the setup of a model of the editor (inline in EndInitialize)
    void SetupModel(g3d::ResourceLoader* loader, g3d::SkeletalModel* model, g3d::ResourceLoader* shared, void* texture);
    // the part animation of a top (inline in EndInitialize)
    void SetupPartAnim(s32 top, const nw::anim::res::ResAnim& anim);

public:
    static BsMyDesignEditModel* s_pInstance;
    // the tilt of the models (degrees)
    static s16 s_Tilt;
    // the scales and the positions of the models
    static f32 s_Scales[MODEL_NUM];
    static nn::math::VEC3 s_Positions[MODEL_NUM];

    g3d::ResourceLoader m_ModelLoaders[MODEL_NUM];           // 0x0014
    g3d::ResourceLoader m_SignboardTextureLoader;            // 0x0D7C fobj_myd_signboard/Textures/season00.bcres
    g3d::ResourceLoader m_StandLoader;                       // 0x0E84 mq_stndA.bcres
    g3d::ResourceLoader m_MaskLoader;                        // 0x0F8C MyDesignEditMask.bcres
    g3d::MaterialAnim m_MaterialAnims[TOPS_NUM];             // 0x1094 the part animations of the tops
    g3d::SkeletalAnim m_UmbrellaAnim;                        // 0x1154 (opened: frame 25)
    g3d::ResourceLoader m_PlaceholderLoader;                 // 0x116C wall_mask_00.bcres (the texture before the design)
    // the textures of the design per model kind (six members: the original builds and destroys them one by one)
    item::ResLoader m_ProHatTextureLoader;                   // 0x1274 the hats of the pro designs (horned, round)
    item::ResLoader m_ConeCapTextureLoader;                  // 0x1388
    item::ResLoader m_EaselTextureLoader;                    // 0x149C
    item::ResLoader m_UmbrellaTextureLoader;                 // 0x15B0
    item::ResLoader m_ShirtTextureLoader;                    // 0x16C4 the shirt and the tops of the pro designs
    item::ResLoader m_SignTextureLoader;                     // 0x17D8 the design sign
    ssys::ma::HeapAllocator m_TextureAllocator;              // 0x18EC "BsMyDesignEditModelTex"
    ssys::ma::HeapAllocator m_SetupAllocator;                // 0x18F4 "BsMyDesignEditModelSetup"
    g3d::SkeletalModel m_Models[MODEL_NUM];                  // 0x18FC
    g3d::SkeletalModel m_StandModel;                         // 0x1998 the caps sit on its bone "set"
    nn::math::MTX34 m_Matrix;                                // 0x19A4
    s16 m_Angle;                                             // 0x19D4 (the design editor turns the model)
    u8 m_Mode;                                               // 0x19D6 Mode
    nn::math::VEC3 m_Offset;                                 // 0x19D8
    s8 m_SetBoneIndex;                                       // 0x19E4 (-1: none)
    bool m_IsTailor;                                         // 0x19E5 the editor is open at the Able Sisters
    g3d::ResourceLoader m_LutLoader;                         // 0x19E8 Lut_fieldobj.bcres
    bool m_IsBouncing;                                       // 0x1AF0
    u16 m_BounceAngle;                                       // 0x1AF2
    u16 m_BounceSpeed;                                       // 0x1AF4
    f32 m_BounceScale;                                       // 0x1AF8
};
ASSERT_OFFSET(BsMyDesignEditModel, m_ModelLoaders, 0x14);
ASSERT_OFFSET(BsMyDesignEditModel, m_SignboardTextureLoader, 0xD7C);
ASSERT_OFFSET(BsMyDesignEditModel, m_MaterialAnims, 0x1094);
ASSERT_OFFSET(BsMyDesignEditModel, m_UmbrellaAnim, 0x1154);
ASSERT_OFFSET(BsMyDesignEditModel, m_ProHatTextureLoader, 0x1274);
ASSERT_OFFSET(BsMyDesignEditModel, m_SignTextureLoader, 0x17D8);
ASSERT_OFFSET(BsMyDesignEditModel, m_TextureAllocator, 0x18EC);
ASSERT_OFFSET(BsMyDesignEditModel, m_Models, 0x18FC);
ASSERT_OFFSET(BsMyDesignEditModel, m_StandModel, 0x1998);
ASSERT_OFFSET(BsMyDesignEditModel, m_Matrix, 0x19A4);
ASSERT_OFFSET(BsMyDesignEditModel, m_Angle, 0x19D4);
ASSERT_OFFSET(BsMyDesignEditModel, m_Offset, 0x19D8);
ASSERT_OFFSET(BsMyDesignEditModel, m_LutLoader, 0x19E8);
ASSERT_OFFSET(BsMyDesignEditModel, m_IsBouncing, 0x1AF0);
ASSERT_OFFSET(BsMyDesignEditModel, m_BounceScale, 0x1AF8);
ASSERT_SIZE(BsMyDesignEditModel, 0x1AFC);
