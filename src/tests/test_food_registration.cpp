// Copyright 2023 The Forgotten Server Authors. All rights reserved.
// Use of this source code is governed by the GPL-2.0 License that can be found in the LICENSE file.

#include "../otpch.h"

#include "test_support.h"

TEST_CASE(every_food_in_the_table_can_be_eaten)
{
	const auto script = std::filesystem::path(__FILE__).parent_path().parent_path().parent_path() /
	                    "data/scripts/actions/others/food.lua";
	std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
	lua_State* L = state.get();
	luaL_openlibs(L);
	CHECK(luaL_dostring(L, R"(
		registered, count, done = {}, 0, false
		function Action()
			return {
				id = function(_, ...)
					for _, id in ipairs({...}) do
						assert(not registered[id], "registered twice: " .. id)
						registered[id] = true
						count = count + 1
					end
				end,
				register = function() done = true end
			}
		end
	)") == LUA_OK);
	CHECK(luaL_dofile(L, script.string().c_str()) == LUA_OK);
	// tortoise egg, meat, ham, peas
	CHECK(luaL_dostring(L, R"(
		assert(done and count == 89, "foods registered: " .. count)
		for _, id in ipairs({5678, 3577, 3582, 11683}) do assert(registered[id], "missing " .. id) end
	)") == LUA_OK);
}

TFS_TEST_MAIN()
