// Copyright 2023 The Forgotten Server Authors. All rights reserved.
// Use of this source code is governed by the GPL-2.0 License that can be found in the LICENSE file.

#include "../otpch.h"

#include "test_support.h"

// The names in config.lua.dist must be the ones ConfigManager reads, or changing them does nothing.
TEST_CASE(shared_experience_distance_uses_the_names_the_server_reads)
{
	const auto root = std::filesystem::path(__FILE__).parent_path().parent_path().parent_path();
	std::ifstream file(root / "src/configmanager.cpp");
	const std::string source{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};

	std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
	lua_State* L = state.get();
	luaL_openlibs(L);
	CHECK(luaL_dofile(L, (root / "config.lua.dist").string().c_str()) == LUA_OK);

	for (const std::string name : {"experienceShareRange", "experienceShareFloors"}) {
		CHECK(source.contains("\"" + name + "\""));
		CHECK(lua_getglobal(L, name.c_str()) == LUA_TNUMBER);
		lua_pop(L, 1);
	}
	for (const char* oldName : {"expShareRange", "expShareFloors"}) {
		CHECK(lua_getglobal(L, oldName) == LUA_TNIL);
		lua_pop(L, 1);
	}
}

TFS_TEST_MAIN()
