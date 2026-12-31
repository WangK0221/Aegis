
#pragma once

#include "CoreMinimal.h"
#include "GlobalManagement.h"

inline FManagementCore<FGlobalManagement> GManagement;

#define GET_PTR() Get(GetWorld())

#define GLOBAL_MANAGEMENT_MACRO() GManagement.GET_PTR()
#define DOLL_MESH_POOL_MANAGE_MACRO() GDollMeshPoolManage.GET_PTR()