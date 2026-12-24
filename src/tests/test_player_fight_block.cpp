// Copyright 2023 The Forgotten Server Authors. All rights reserved.
// Use of this source code is governed by the GPL-2.0 License that can be found in the LICENSE file.

#include "../otpch.h"

#include "../configmanager.h"
#include "../player.h"
#include "test_support.h"

namespace {
struct Fixture
{
	int64_t oldBlock = ConfigManager::getInteger(ConfigManager::PZ_LOCKED);
	int64_t oldSkull = ConfigManager::getInteger(ConfigManager::WHITE_SKULL_TIME);
	std::shared_ptr<Player> player = std::make_shared<Player>(nullptr);

	Fixture()
	{
		ConfigManager::setInteger(ConfigManager::PZ_LOCKED, 60000);
		ConfigManager::setInteger(ConfigManager::WHITE_SKULL_TIME, 15 * 60);
		player->setGroup(std::make_shared<Group>());
	}
	~Fixture()
	{
		ConfigManager::setInteger(ConfigManager::PZ_LOCKED, oldBlock);
		ConfigManager::setInteger(ConfigManager::WHITE_SKULL_TIME, oldSkull);
	}

	int32_t ticks() const
	{
		const auto condition = player->getCondition(CONDITION_INFIGHT, CONDITIONID_DEFAULT);
		return condition ? condition->getTicks() : 0;
	}
};
} // namespace

TEST_CASE(a_normal_fight_lasts_one_minute)
{
	Fixture f;
	f.player->addInFightTicks();
	CHECK(f.ticks() == 60000);
	CHECK(!f.player->isPzLocked());
}

TEST_CASE(killing_a_player_blocks_for_white_skull_time)
{
	Fixture f;
	f.player->addInFightTicks();
	f.player->addInFightTicks(true);
	CHECK(f.ticks() == 15 * 60 * 1000);
	CHECK(f.player->isPzLocked());

	// A later hit on a monster must not shorten it
	f.player->addInFightTicks();
	CHECK(f.ticks() == 15 * 60 * 1000);
	CHECK(f.player->isPzLocked());
}

TEST_CASE(login_restores_only_the_long_block)
{
	Fixture f;
	const auto login = [&](int32_t ticks) {
		auto player = std::make_shared<Player>(nullptr);
		player->setGroup(std::make_shared<Group>());
		player->addCondition(Condition::createCondition(CONDITIONID_DEFAULT, CONDITION_INFIGHT, ticks, 0));
		player->restorePzLock();
		return player->isPzLocked();
	};
	CHECK(!login(60000));
	CHECK(login(14 * 60 * 1000));
}

TEST_CASE(a_very_long_white_skull_time_does_not_overflow)
{
	Fixture f;
	ConfigManager::setInteger(ConfigManager::WHITE_SKULL_TIME, std::numeric_limits<int64_t>::max());
	f.player->addInFightTicks(true);
	CHECK(f.ticks() > 60000);
}

TFS_TEST_MAIN()
