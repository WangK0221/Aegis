#include "PlayerSkillData.h"

FPlayerSkillData::FPlayerSkillData()
	:FSkillData()
{
    Init();
}


void FPlayerSkillData::Init()
{
	FSkillData::Init();
	SkillNumber = 0;
}
