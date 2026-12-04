/*
 * Copyright (C) 2026 Zhou Qiankang <wszqkzqk@qq.com>
 *
 * SPDX-License-Identifier: LGPL-3.0-or-later
 *
 * This file is part of PvZ-Portable.
 *
 * PvZ-Portable is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * PvZ-Portable is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with PvZ-Portable. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef PVZP_LAWN_PROJECTILE_H
#define PVZP_LAWN_PROJECTILE_H

#include <cstdint>
#include "../ConstEnums.h"
#include "GameObject.h"

class Plant;
class Zombie;
namespace Sexy
{
	class Graphics;
};
using namespace Sexy;

class ProjectileDefinition
{
public:
	ProjectileType          mProjectileType;
	int32_t                 mImageRow;
	int32_t                 mDamage;
};
extern const ProjectileDefinition gProjectileDefinition[NUM_PROJECTILES];

class Projectile : public GameObject
{
public:
	int32_t                 mFrame;
	int32_t                 mNumFrames;
	int32_t                 mAnimCounter;
	float                   mPosX;
	float                   mPosY;
	float                   mPosZ;
	float                   mVelX;
	float                   mVelY;
	float                   mVelZ;
	float                   mAccZ;
	float                   mShadowY;
	bool                    mDead;
	int32_t                 mAnimTicksPerFrame;
	ProjectileMotion        mMotionType;
	ProjectileType          mProjectileType;
	int32_t                 mProjectileAge;
	int32_t                 mClickBackoffCounter;
	float                   mRotation;
	float                   mRotationSpeed;
	bool                    mOnHighGround;
	int32_t                 mDamageRangeFlags;
	int32_t                 mHitTorchwoodGridX;
	int32_t                 mChallengePierce;     // dan xuyen: so zombie con lai co the xuyen qua
	ZombieID                mChallengePierceID;   // zombie vua trung (tranh trung lap 2 lan)
	float                   mChallengeKnockPx;    // day lui theo nguoi ban (chi puff-shroom set)
	int32_t                 mChallengeDmg;        // dame rieng (0 = dung dame mac dinh): xuong rong 800, meo one shoot
	bool                    mChallengeHypno;      // dan dau 4 nong: thoi mien ke dich trung dan
	int32_t                 mChallengeChill;      // dan cham: so tick chill (nam lun nuoc)
	bool                    mChallengeCattail;    // dan meo: kill hoi refresh cho goi cattail
	bool                    mChallengeFreeze;     // v23: dan dau bang: dong bang (butter) ke dich trung dan
	bool                    mChallengeHoming;     // khe: sao tu duoi dich
	int32_t                 mChallengeLife;       // khe: so tick ton tai con lai (0 = thuong)
	int32_t                 mChallengeBurn;       // dau sau split: +dame lua + xoa cham
	int32_t                 mChallengeStack;      // nam lun/nuoc: dame tich luy cong them
	bool                    mChallengeNuke;       // v26: bap ngo: no toan map khi cham dich
	bool                    mChallengeNoUmbrella; // v27: bong ro dau van tho: xuyen o du
	int32_t                 mChallengePlantDmg;   // v27: dame rieng khi bong trung cay (0 = dame mac dinh)
	AttachmentID            mAttachmentID;
	float                   mCobTargetX;
	int32_t                 mCobTargetRow;
	ZombieID                mTargetZombieID;
	int32_t                 mLastPortalX;

public:
	Projectile();
	~Projectile();

	void                    ProjectileInitialize(int theX, int theY, int theRenderOrder, int theRow, ProjectileType theProjectileType);
	void                    Update();
	void                    Draw(Graphics* g);
	void                    DrawShadow(Graphics* g);
	void                    Die();
	void                    DoImpact(Zombie* theZombie);
	void                    UpdateMotion();
	void                    CheckForCollision();
	Zombie*                 FindCollisionTarget();
	void                    UpdateLobMotion();
	void                    CheckForHighGround();
	bool                    CantHitHighGround();
	void                    DoSplashDamage(Zombie* theZombie);
	const ProjectileDefinition&   GetProjectileDef();
	unsigned int            GetDamageFlags(Zombie* theZombie/* = nullptr*/);
	Rect                    GetProjectileRect();
	void                    UpdateNormalMotion();
	Plant*                  FindCollisionTargetPlant();
	void                    ConvertToFireball(int theGridX);
	void                    ConvertToPea(int theGridX);
	bool                    IsSplashDamage(Zombie* theZombie/* = nullptr*/);
	void                    PlayImpactSound(Zombie* theZombie);
	bool                    IsZombieHitBySplash(Zombie* theZombie);
	bool                    PeaAboutToHitTorchwood();

};

#endif
