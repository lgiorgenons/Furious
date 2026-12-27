// ==========================================================================
//  Made by "broskie38." on unknowncheats !!
//  Updated for ROB RUN / Steam 4262460 / build 27672270 / 2026-12-25
// ==========================================================================

#pragma once

#include <cstdint>

namespace offsets {

    namespace Il2Cpp {
        constexpr uint64_t Class_Name = 0x10;
        constexpr uint64_t Class_Namespace = 0x18;
        constexpr uint64_t Class_StaticFields = 0xB8;
        constexpr uint64_t Image_Name = 0x00;
    }

    // TypeInfo slots (GameAssembly + RVA -> Il2CppClass*) - Build 27672270
    namespace TiSlot {
        constexpr uint64_t Game = 0x8B4B968;
        constexpr uint64_t BattleCameraModel = 0x8DB6438;
        constexpr uint64_t BattleCharacterModel = 0x8E1B520;
        constexpr uint64_t WorldEntitiesModel = 0x8E3E958;
        constexpr uint64_t GameModels = 0x8E40EB8;
        constexpr uint64_t WeaponDescriptions = 0x8E09DE8;
        constexpr uint64_t PlayerClientModel = 0x8E2BAC0;
        constexpr uint64_t PlayerEntityModel = 0x8E2C7B0;
        constexpr uint64_t BattleCharacterEntityModel = 0x8E8BDF8;
        // Legacy aliases kept for compatibility
        constexpr uint64_t BattleModel = 0x8265610; // stale
        constexpr uint64_t CinemachineCore = 0x81F00C8; // removed
    }

    namespace Object {
        constexpr uint64_t Klass = 0x00;
    }

    namespace Chain {
        constexpr uint64_t UnityEntry_Game = 0x28;
        constexpr uint64_t Game_GameModel = 0xC8;              // updated (was 0xB8)
        constexpr uint64_t GameModel_BattleModel = 0x20;       // updated (was 0xA0)
        constexpr uint64_t BattleModel_WorldEntities = 0x528;  // updated (was 0x518)
        constexpr uint64_t BattleModel_BattleCamera = 0x360;   // updated (was 0x358)
        constexpr uint64_t BattleModel_PlayerRotation = 0x40;
        constexpr uint64_t BattleModel_BattleInput = 0x50;
        constexpr uint64_t BattleModel_BattleEntities = 0xC0;  // updated (was 0x180)
        constexpr uint64_t BattleModel_AimTarget = 0x198;
        constexpr uint64_t BattleEntities_Player = 0x40;       // updated (was 0xA0)
        constexpr uint64_t BattleEntities_WorldEntities = 0x20;
        constexpr uint64_t PlayerEntity_ClientModel = 0x20;
        constexpr uint64_t PlayerEntity_ServerModel = 0x38;
        constexpr uint64_t PlayerEntity_PublicId = 0x28;
        constexpr uint64_t WorldEntities_BattleChars = 0x18;
        constexpr uint64_t WorldEntities_NotSpawned = 0x10;
        constexpr uint64_t WorldEntities_Containers = 0x20;
        constexpr uint64_t WorldEntities_Vehicles = 0x58;
        constexpr uint64_t WorldEntities_Cars = 0x60;
        constexpr uint64_t WorldEntities_Helicopters = 0x68;
        constexpr uint64_t WorldEntities_Loots = 0x38;
        constexpr uint64_t WorldEntities_HideObjects = 0x1B0;
    }

    namespace LootModel {
        constexpr uint64_t Id = 0x10;
        constexpr uint64_t Transform = 0x20;
        constexpr uint64_t InteractPositionModel = 0x28;
        constexpr uint64_t BagDescription = 0x30;
        constexpr uint64_t Role = 0x38;
    }

    namespace TransformModel {
        constexpr uint64_t X = 0x10;
        constexpr uint64_t Y = 0x18;
        constexpr uint64_t Z = 0x20;
    }

    namespace Dict {
        constexpr uint64_t Entries = 0x18;
        constexpr uint64_t Count = 0x20;
        constexpr uint64_t ArrayData = 0x20;
        constexpr uint64_t EntrySize = 0x18;
        constexpr uint64_t EntryKey = 0x08;
        constexpr uint64_t EntryValue = 0x10;
    }

    namespace List {
        constexpr uint64_t Items = 0x10;
        constexpr uint64_t Size = 0x18;
        constexpr uint64_t ArrayData = 0x20;
    }

    namespace Loot {
        constexpr uint64_t Updater_ScreenContent = 0x68;
        constexpr uint64_t ScreenContent_RevealViews = 0x540;
        constexpr uint64_t RevealViews_List = 0x18;
        constexpr uint64_t List_Items = 0x10;
        constexpr uint64_t List_Size = 0x18;
        constexpr uint64_t Array_Data = 0x20;
        constexpr uint64_t Pair_Stride = 0x18;
        constexpr uint64_t Pair_Description = 0x10;
        constexpr uint64_t Description_TimeToOneCell = 0x58;
        constexpr uint64_t Description_ShineDuration = 0x40;
        constexpr uint64_t Description_IconDuration = 0x68;
    }

    namespace ViewChain {
        constexpr uint64_t Updater_CharacterViews = 0xE8;      // updated (was 0x18)
        constexpr uint64_t CharacterView_Animation = 0x28;
        constexpr uint64_t Animation_HeadControl = 0x28;
        constexpr uint64_t Animation_Sibling = 0x30;
        constexpr uint64_t HeadControl_Neck = 0x20;
        constexpr uint64_t HeadControl_Head = 0x28;
        constexpr uint64_t HeadControl_SpineTop = 0x30;
    }

    namespace BattleCharacterConfig {
        constexpr uint64_t MaxHealth = 0x28;
        constexpr uint64_t CriticalHealth = 0x2C;
    }

    namespace BattleCharacter {
        constexpr uint64_t PrivateModel = 0x10;
        constexpr uint64_t Data = 0x40;
        constexpr uint64_t Config = 0x48;
        constexpr uint64_t Transform = 0x58;
        constexpr uint64_t Id = 0x38;
        constexpr uint64_t ReplicatedTransform = 0x60;
        constexpr uint64_t LookDirection = 0x70;
        constexpr uint64_t ReplicatedLookDirection = 0x78;
        constexpr uint64_t Input = 0x98;
        constexpr uint64_t LastInput = 0xA0;
        constexpr uint64_t MoveInput = 0xA8;
        constexpr uint64_t LookDirectionInput = 0xB0;
        constexpr uint64_t Velocity = 0xB8;
        constexpr uint64_t IsDead = 0xF0;
        constexpr uint64_t ShotArgsModel = 0xF8;
        constexpr uint64_t SkeletonModel = 0x138;
        constexpr uint64_t Weapon = 0x150;
        constexpr uint64_t CrouchModel = 0x160;
        constexpr uint64_t HasArmor = 0x1B8;
        constexpr uint64_t Nickname = 0x1C0;
        constexpr uint64_t InVehicleModel = 0x1D0;
        constexpr uint64_t StateModel = 0x1E8;
        constexpr uint64_t Role = 0x210;
        constexpr uint64_t CustomizationModel = 0x238;
        constexpr uint64_t PlayerBattleModel = 0x260;
        constexpr uint64_t KnockoutModel = 0x2A0;
        constexpr uint64_t CapsuleCollider = 0x320;
    }

    namespace BattleCharacterData {
        constexpr uint64_t CommonData = 0x20;
        constexpr uint64_t PrivateData = 0x28;
        constexpr uint64_t PublicData = 0x30;
    }

    namespace CommonData {
        constexpr uint64_t Position = 0x28;
        constexpr uint64_t IsDead = 0xE0;
        constexpr uint64_t VehicleEntityId = 0xF0;
        constexpr uint64_t VehicleSeatSlot = 0xF8;
    }

    namespace BattleCharacterPublicData {
        constexpr uint64_t ShotPosition = 0x20;
        constexpr uint64_t ShotDirection = 0x28;
        constexpr uint64_t ShotWeapon = 0x30;
        constexpr uint64_t HasArmor = 0x38;
        constexpr uint64_t VehicleType = 0x40;
        constexpr uint64_t Nickname = 0x48;
    }

    namespace BattleCharacterStateModel {
        constexpr uint64_t IsDead = 0x10;
        constexpr uint64_t InVehicle = 0x18;
        constexpr uint64_t Hidden = 0x20;
        constexpr uint64_t Knockout = 0x30;
    }

    namespace CharacterHideObjectState {
        constexpr uint64_t IdData = 0x10;
    }

    namespace InVehicleModel {
        constexpr uint64_t EntityId = 0x10;
        constexpr uint64_t SeatSlot = 0x18;
        constexpr uint64_t VehicleType = 0x20;
    }

    namespace CrouchModel {
        constexpr uint64_t IsCrouching = 0x10;
    }

    namespace KnockoutModel {
        constexpr uint64_t Phase = 0x18;
    }

    namespace HideObjectModel {
        constexpr uint64_t EntityId = 0x10;
        constexpr uint64_t Description = 0x18;
    }

    namespace HideObjectDescription {
        constexpr uint64_t EntityId = 0x20;
        constexpr uint64_t Position = 0x30;
        constexpr uint64_t Orientation = 0x3C;
        constexpr uint64_t InteractPoint = 0x4C;
    }

    namespace ShotArgs {
        constexpr uint64_t Position = 0x10;
        constexpr uint64_t Direction = 0x18;
        constexpr uint64_t Weapon = 0x20;
        constexpr uint64_t StartOffset = 0x28;
    }

    namespace BattleCharacterPrivate {
        constexpr uint64_t Health = 0x1B0;
    }

    namespace HealthModel {
        constexpr uint64_t HealthData = 0x10;
        constexpr uint64_t IsDead = 0x18;
        constexpr uint64_t MaxAmount = 0x20;
        constexpr uint64_t CriticalHealth = 0x24;
    }

    namespace BattleCharacterPrivateData {
        constexpr uint64_t Health = 0x38;
    }

    namespace PartyMember {
        constexpr uint64_t EntityId = 0x40;
        constexpr uint64_t Health = 0x50;
        constexpr uint64_t Armor = 0x58;
    }

    namespace Car {
        constexpr uint64_t OwnerRole = 0x48;
        constexpr uint64_t Transform = 0xC0;
        constexpr uint64_t Seats = 0xE0;
    }

    namespace VehicleModel {
        constexpr uint64_t Transform = 0x28;
    }
    namespace Helicopter {
        constexpr uint64_t Transform = 0x70;
    }

    namespace VehicleSeatsModel {
        constexpr uint64_t Data = 0x10;
    }

    namespace VehicleSeatData {
        constexpr uint64_t Occupied = 0x20;
        constexpr uint64_t EntityId = 0x28;
    }

    namespace VehicleTransform {
        constexpr uint64_t PositionPrim = 0x10;
        constexpr uint64_t OrientationPrim = 0x18;
        constexpr uint64_t CenterOfMass = 0x38;
        constexpr uint64_t CenterOfMassPivot = 0x54;
    }

    namespace VehicleVelocity {
        constexpr uint64_t Model = 0x10;
        constexpr uint64_t Payload = 0x18;
    }
    namespace CarVelocity {
        constexpr uint64_t Linear = 0xC8;
        constexpr uint64_t Angular = 0xD0;
    }
    namespace VehicleVel {
        constexpr uint64_t Linear = 0x60;
        constexpr uint64_t Angular = 0x68;
    }
    namespace HelicopterVel {
        constexpr uint64_t Linear = 0x78;
        constexpr uint64_t Angular = 0x80;
    }

    namespace ReadOnlyDict {
        constexpr uint64_t Dictionary = 0x10;
    }

    namespace Skeleton {
        constexpr uint64_t Description = 0x10;
        constexpr uint64_t BonesData = 0x18;
        constexpr uint64_t CfgBonesCount = 0x10;
        constexpr uint64_t CfgBoneDataSize = 0x14;
        constexpr uint64_t CfgLocalOriOff = 0x18;
        constexpr uint64_t CfgModelOriOff = 0x1C;
        constexpr uint64_t CfgLengthOff = 0x20;
        constexpr uint64_t CfgHierarchy = 0x28;
        constexpr uint64_t CfgMaxChildren = 0x30;
        constexpr uint64_t CfgRootIndex = 0x34;
        constexpr uint64_t CfgLegsIndex = 0x38;
        constexpr uint64_t CfgSpine2Index = 0x3C;
        constexpr uint64_t CfgSpine3Index = 0x40;
        constexpr uint64_t CfgNeckIndex = 0x44;
        constexpr uint64_t CfgHead1Index = 0x48;
        constexpr uint64_t CfgHead2Index = 0x4C;
        constexpr int      MaxBones = 96;
    }

    namespace RoleDescription {
        constexpr uint64_t Id = 0x10;
        constexpr uint64_t Index = 0x18;
    }

    namespace CharacterSlots {
        constexpr uint64_t Model = 0x98;                       // updated (was 0x88)
        constexpr uint64_t SlotByEntity = 0x18;
        constexpr uint64_t SlotModelData = 0x10;
        constexpr uint64_t SlotEntityId = 0x20;
        constexpr uint64_t SlotNickname = 0x20;                // note: BattleCharacterSlotData.Nickname removed
        constexpr uint64_t SlotClanTag = 0x30;
    }

    namespace CharacterTransform {
        constexpr uint64_t X = 0x10, Y = 0x14, Z = 0x18;
        constexpr uint64_t Pitch = 0x1C, Yaw = 0x20, Roll = 0x24;
    }

    namespace Noclip {
        constexpr uint64_t PrivateCtrl = 0x2D8;
        constexpr uint64_t CtrlState = 0x20;
        constexpr uint64_t CtrlConfig = 0x50;
        constexpr uint64_t CtrlAirY = 0x8C;
        constexpr uint64_t CtrlAirX = 0x90;
        constexpr uint64_t CtrlAirZ = 0x94;
        constexpr uint64_t CtrlImpulse = 0x98;
        constexpr uint64_t CfgRadiusVs = 0x14;
        constexpr uint64_t CfgRadius = 0x18;
        constexpr uint64_t CfgStandLen = 0x1C;
        constexpr uint64_t CfgCrouchLen = 0x20;
        constexpr uint64_t CfgGravUp = 0x58;
        constexpr uint64_t CfgGravDown = 0x5C;
        constexpr uint64_t LastPosition = 0x68;
    }

    namespace AntiTp {
        constexpr uint64_t PhysScenePos = 0x4371DA0;
        constexpr uint64_t StuckFalling = 0x40FB090;
        constexpr uint64_t InVehicleXf = 0x40FC870;
        constexpr uint64_t PhysPredict = 0x9513D0;

        constexpr uint64_t PhysScenePosSig = 0x4857415541535540ULL;
        constexpr uint64_t StuckFallingSig = 0x68EC834855415540ULL;
        constexpr uint64_t InVehicleXfSig = 0x8D48574156415540ULL;
        constexpr uint64_t PhysPredictSig = 0x38418B4828EC8348ULL;
    }

    // Auf 0x0 gesetzt, damit sdk.hpp nicht alte RVAs scannt und sauber auf Chain zurückfällt
    namespace Getter {
        constexpr uint64_t WorldEntitiesModel = 0x0;
        constexpr uint64_t BattleCameraModel = 0x0;
        constexpr uint64_t BattleCharacters = 0x0;
        constexpr uint64_t BattleEntitiesModel = 0x0;
        constexpr uint64_t BattleEntitiesPlayer = 0x0;
        constexpr uint64_t BattleCharacterHealth = 0x0;
        constexpr uint64_t BattleCharacterTransform = 0x0;
    }

    namespace ManagedString {
        constexpr uint64_t Length = 0x10;
        constexpr uint64_t Chars = 0x14;
    }

    namespace Capsule {
        constexpr uint64_t Radius = 0x10;
        constexpr uint64_t Length = 0x14;
        constexpr uint64_t DistanceToGround = 0x18;
    }

    namespace ReplicatedTransform {
        constexpr uint64_t PositionData = 0x10;
    }

    namespace PrimitiveData {
        constexpr uint64_t Value = 0x18;
    }

    namespace Camera {
        constexpr uint64_t Position = 0x4C;                    // updated (was 0x70)
        constexpr uint64_t Orientation = 0x14;
        constexpr uint64_t LookAtCameraOrientation = 0x60;
        constexpr uint64_t Forward = 0x40;                     // updated (was 0x24)
        constexpr uint64_t Right = 0x64;                       // updated (was 0x30)
        constexpr uint64_t Up = 0x58;                          // updated (was 0x54)
        constexpr uint64_t DistanceToFollowTarget = 0x70;      // updated (was 0x60)
        constexpr uint64_t FloatsFromBase = 0x10;
    }

    namespace Cinemachine {
        constexpr uint64_t Brain_ActiveBrains = 0x00;
        constexpr uint64_t List_Items = 0x10;
        constexpr uint64_t List_Size = 0x18;
        constexpr uint64_t Array_Data = 0x20;
        constexpr uint64_t Brain_OutputCam = 0x60;
        constexpr uint64_t Brain_BlendManager = 0x88;
        constexpr uint64_t Brain_StateLensFov = 0x90;
        constexpr uint64_t BlendMgr_LiveBlend = 0x28;
        constexpr uint64_t Blend_CamA = 0x10;
        constexpr uint64_t Blend_CamB = 0x18;
        constexpr uint64_t NewCam_LensFov = 0xB8;
        constexpr uint64_t Vcam_LensFov = 0xB0;
        constexpr uint64_t Freelook_LensFov = 0xB4;
        constexpr uint64_t Mix_Children = 0xD8;
        constexpr uint64_t Mix_Weight0 = 0x208;
        constexpr uint64_t Tpso_Cameras = 0xA0;
        constexpr uint64_t Tpso_Weights = 0xA8;
    }

    namespace AimUpdater {
        constexpr uint64_t AimTargetModel = 0x28;
        constexpr uint64_t BattleEntitiesModel = 0x30;
        constexpr uint64_t CinemachineBrain = 0x48;
    }

    namespace UnityCamera {
        constexpr uint64_t CachedPtr = 0x10;
        constexpr uint64_t WorldToCameraMatrix = 0x70;
    }

    namespace Silent {
        constexpr uint64_t BattleInput = 0x50;
        constexpr uint64_t InputLook = 0x18;
        constexpr uint64_t InputTargetAiming = 0x30;
        constexpr uint64_t InputLookChanged = 0x32;
        constexpr uint64_t InputShotLook = 0x38;
        constexpr uint64_t BattleShotAuto = 0x1F8;
        constexpr uint64_t BattleShotSingle = 0x200;
        constexpr uint64_t ShotIntentionModel = 0x1F0;
        constexpr uint64_t ShotIntentionIsSet = 0x10;
        constexpr uint64_t ShotParamsIsSet = 0x10;
        constexpr uint64_t ShotParamsLook = 0x20;
        constexpr uint64_t ShotArgsLook = 0x18;
        constexpr uint64_t ShotArgsPosition = 0x10;

        constexpr uint64_t ShotArgsSetPosCall = 0x48EA7CE;
        constexpr uint64_t ShotArgsSetDirCall = 0x48EA7E5;

        constexpr uint64_t LookSkip = 0xA95BE6;
        constexpr uint64_t ShotStoreManual = 0xA95D4D;
        constexpr uint64_t ShotStoreAuto = 0xA87017;
        constexpr uint64_t ShotCurXYManual = 0xA95D10;
        constexpr uint64_t ShotCurZManual = 0xA95D19;
        constexpr uint64_t ShotPrevXYManual = 0xA95D22;
        constexpr uint64_t ShotPrevZManual = 0xA95D2B;
        constexpr uint64_t ShotCurXYAuto = 0xA86FD1;
        constexpr uint64_t ShotCurZAuto = 0xA86FDA;
        constexpr uint64_t ShotPrevXYAuto = 0xA86FE3;
        constexpr uint64_t ShotPrevZAuto = 0xA86FEC;
    }

    namespace BattleCharacterModel {
        constexpr uint64_t LookDirection = 0x70;
        constexpr uint64_t LastLookDirection = 0x88;
        constexpr uint64_t LookDirectionInput = 0xB0;
        constexpr uint64_t ShotInterpolation = 0x108;
    }

    namespace LookDirectionModel {
        constexpr uint64_t Value = 0x10;
        constexpr uint64_t Yaw = 0x1C;
        constexpr uint64_t Pitch = 0x20;
    }

    namespace LookDirectionInputModel {
        constexpr uint64_t X = 0x10;
        constexpr uint64_t Y = 0x14;
        constexpr uint64_t Contains = 0x18;
    }

    namespace PlayerRotationInputModel {
        constexpr uint64_t Yaw = 0x10;
        constexpr uint64_t Pitch = 0x14;
        constexpr uint64_t Roll = 0x18;
        constexpr uint64_t Rotation = 0x1C;
        constexpr uint64_t Look = 0x2C;
    }

    namespace LastLookDirectionModel {
        constexpr uint64_t Yaw = 0x10;
        constexpr uint64_t Pitch = 0x14;
        constexpr uint64_t Direction = 0x18;
    }

    namespace ShotInterpolationModel {
        constexpr uint64_t LookDirection = 0x1C;
    }

    namespace ItemHands {
        constexpr uint64_t InHands = 0x170;
        constexpr uint64_t Wrap = 0x10;
        constexpr uint64_t Data = 0x10;
        constexpr uint64_t Value = 0x18;
        constexpr uint64_t Ident = 0x10;
    }

    namespace Vis {
        constexpr float CharacterHeight = 1.55f;
        constexpr float CharacterRadius = 0.40f;
        constexpr float MinHeight = 0.5f;
        constexpr float MaxHeight = 3.0f;

        constexpr float SeatHeight = 0.62f;
        constexpr float SeatDrop = 0.55f;
        constexpr float SeatedHeight = 1.05f;
        constexpr float SeatedRadius = 0.32f;

        constexpr float MaxJump = 40.0f;
        constexpr int   JumpVotes = 12;
    }

}