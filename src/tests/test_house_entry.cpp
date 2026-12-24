// Copyright 2023 The Forgotten Server Authors. All rights reserved.
// Use of this source code is governed by the GPL-2.0 License that can be found in the LICENSE file.

#include "../otpch.h"

#include "../house.h"
#include "../housetile.h"
#include "../player.h"
#include "test_support.h"

namespace {
constexpr uint16_t groundId = 100;
constexpr uint16_t wallId = 101;
constexpr uint16_t doorId = 102;

void setType(uint16_t id, itemgroup_t group, bool solid)
{
	auto& type = Item::items.getItemType(id);
	type.id = id;
	type.group = group;
	type.blockSolid = solid;
	type.moveable = false;
	type.alwaysOnTop = false;
}

std::shared_ptr<Player> makePlayer(uint32_t guid, uint64_t flags)
{
	auto player = std::make_shared<Player>(nullptr);
	player->setGUID(guid);
	player->setName("Visitor");
	auto group = std::make_shared<Group>();
	group->flags = flags;
	player->setGroup(group);
	return player;
}

struct Fixture
{
	std::shared_ptr<House> house = std::make_shared<House>(900);
	std::shared_ptr<Player> stranger = makePlayer(5, 0);
	std::shared_ptr<Player> invited = makePlayer(6, PlayerFlag_CanEditHouses);
	std::vector<std::shared_ptr<HouseTile>> tiles;

	Fixture()
	{
		static const bool loaded = Item::items.loadFromOtb(
		    (std::filesystem::path(__FILE__).parent_path().parent_path().parent_path() / "data/items/items.otb").string());
		CHECK(loaded);
		setType(groundId, ITEM_GROUP_GROUND, false);
		setType(wallId, ITEM_GROUP_NONE, true);
		setType(doorId, ITEM_GROUP_NONE, true);
	}

	static std::shared_ptr<Door> door(uint32_t number)
	{
		auto door = std::make_shared<Door>(doorId);
		if (number != 0) {
			door->setDoorId(number);
		}
		return door;
	}

	HouseTile& tile(const std::shared_ptr<Item>& item)
	{
		auto& tile = tiles.emplace_back(std::make_shared<HouseTile>(100, 100, 7, house));
		tile->internalAddThing(0, std::make_shared<Item>(groundId).get());
		if (item) {
			tile->internalAddThing(0, item.get());
		}
		return *tile;
	}
};
} // namespace

TEST_CASE(stranger_is_told_about_the_invitation_only_where_one_could_enter)
{
	Fixture f;
	CHECK(!f.house->isInvited(f.stranger.get()));
	auto& free = f.tile(nullptr);
	auto& wall = f.tile(std::make_shared<Item>(wallId));
	auto& window = f.tile(Fixture::door(0)); // windows such as 7025 are of the door type
	auto& closedDoor = f.tile(Fixture::door(1));

	CHECK(free.queryAdd(0, *f.stranger, 1, 0) == RETURNVALUE_PLAYERISNOTINVITED);
	CHECK(closedDoor.queryAdd(0, *f.stranger, 1, 0) == RETURNVALUE_PLAYERISNOTINVITED);
	CHECK(wall.queryAdd(0, *f.stranger, 1, 0) == RETURNVALUE_NOTPOSSIBLE);
	CHECK(window.queryAdd(0, *f.stranger, 1, 0) == RETURNVALUE_NOTPOSSIBLE);
	CHECK(wall.queryAdd(0, *f.stranger, 1, FLAG_PATHFINDING) == RETURNVALUE_NOTPOSSIBLE);

	// Map::placeCreature ignores blocking items and looks for this exact answer at login.
	CHECK(wall.queryAdd(0, *f.stranger, 1, FLAG_IGNOREBLOCKITEM) == RETURNVALUE_PLAYERISNOTINVITED);

	f.house->setType(HOUSE_TYPE_GUILDHALL);
	CHECK(free.queryAdd(0, *f.stranger, 1, 0) == RETURNVALUE_ONLYGUILDMEMBERSMAYENTER);
	CHECK(wall.queryAdd(0, *f.stranger, 1, 0) == RETURNVALUE_NOTPOSSIBLE);
}

TEST_CASE(invited_player_is_stopped_by_walls_only)
{
	Fixture f;
	CHECK(f.house->isInvited(f.invited.get()));
	CHECK(f.tile(nullptr).queryAdd(0, *f.invited, 1, 0) == RETURNVALUE_NOERROR);
	CHECK(f.tile(std::make_shared<Item>(wallId)).queryAdd(0, *f.invited, 1, 0) != RETURNVALUE_NOERROR);
	CHECK(f.tile(Fixture::door(1)).queryAdd(0, *f.invited, 1, 0) != RETURNVALUE_NOERROR);
}

TFS_TEST_MAIN()
