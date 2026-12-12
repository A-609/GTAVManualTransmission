/*
 * Original VehicleBone code in C# by AlexGuirre, from VehicleGadgetsPlus
 * https://github.com/alexguirre/VehicleGadgetsPlus
 */

#include "VehicleBone.h"
#include "VehicleExtensions.hpp"
#include "NativeMemory.hpp"
#include <inc/natives.h>
#include <map>

using VExt = VehicleExtensions;

namespace {
    std::map<std::pair<Hash, int>, NativeMatrix4x4> matrixCache;

    // Walks CVehicle -> fragInst -> cache entry -> skeleton -> object matrices and returns the matrix
    // of the bone, or nullptr when any link is missing/unreadable (vehicle streaming out, bone
    // index out of range, layout change on a new game build, ...).
    NativeMatrix4x4* ResolveObjectMatrix(Vehicle vehicle, int boneIndex) {
        if (boneIndex < 0)
            return nullptr;

        auto address = VExt::GetAddress(vehicle);
        if (address == nullptr || !mem::IsReadable(address + 0x30, sizeof(uint64_t)))
            return nullptr;

        auto inst = *reinterpret_cast<VehicleBones::fragInstGta**>(address + 0x30);
        if (!mem::IsReadable(inst, sizeof(VehicleBones::fragInstGta)))
            return nullptr;

        auto cacheEntry = inst->CacheEntry;
        if (!mem::IsReadable(cacheEntry, sizeof(VehicleBones::fragCacheEntry)))
            return nullptr;

        auto skeleton = cacheEntry->Skeleton;
        if (!mem::IsReadable(skeleton, sizeof(VehicleBones::crSkeleton)))
            return nullptr;

        if (boneIndex >= skeleton->NumBones || skeleton->ObjectMatrices == nullptr)
            return nullptr;

        NativeMatrix4x4* matrix = &skeleton->ObjectMatrices[boneIndex];
        if (!mem::IsReadable(matrix, sizeof(NativeMatrix4x4)))
            return nullptr;

        return matrix;
    }
}

void VehicleBones::RotateAxisAbsolute(Vehicle vehicle, int index, Vector3 axis, float radians) {
    auto model = ENTITY::GET_ENTITY_MODEL(vehicle);
    auto originalMatrix = matrixCache.find(std::make_pair(model, index));
    if (originalMatrix == matrixCache.end()) {
        return;
    }

    NativeMatrix4x4* matrix = ResolveObjectMatrix(vehicle, index);
    if (matrix == nullptr)
        return;

    NativeMatrix4x4 o = originalMatrix->second;
    Vector3 scalar { 1.0f, 1.0f, 1.0f };
    o = Scaling(scalar) * RotationAxis(axis, radians) * o;

    *matrix = o;
}

void VehicleBones::RotateAxis(Vehicle vehicle, int index, Vector3 axis, float radians) {
    NativeMatrix4x4* matrix = ResolveObjectMatrix(vehicle, index);
    if (matrix == nullptr)
        return;

    Vector3 scalar { 1.0f, 1.0f, 1.0f };
    NativeMatrix4x4 newMatrix = Scaling(scalar) * RotationAxis(axis, radians) * (*matrix);
    *matrix = newMatrix;
}

void VehicleBones::Scale(Vehicle vehicle, int boneIndex, Vector3 scalar) {
    NativeMatrix4x4* matrix = ResolveObjectMatrix(vehicle, boneIndex);
    if (matrix == nullptr)
        return;

    NativeMatrix4x4 newMatrix = Scaling(scalar) * (*matrix);
    *matrix = newMatrix;
}

void VehicleBones::RegisterMatrix(Vehicle vehicle, const char* boneName) {
    auto boneIdx = ENTITY::GET_ENTITY_BONE_INDEX_BY_NAME(vehicle, boneName);
    if (boneIdx != -1)
        VehicleBones::RegisterMatrix(vehicle, boneIdx);
}

void VehicleBones::RegisterMatrix(Vehicle vehicle, int boneIndex) {
    auto model = ENTITY::GET_ENTITY_MODEL(vehicle);

    if (matrixCache.find(std::make_pair(model, boneIndex)) == matrixCache.end()) {
        NativeMatrix4x4* matrix = ResolveObjectMatrix(vehicle, boneIndex);
        if (matrix == nullptr)
            return;

        matrixCache[std::make_pair(model, boneIndex)] = *matrix;
    }
}
