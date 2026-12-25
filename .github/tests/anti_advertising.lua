-- The advertising filter stops addresses and names of other servers, not everyday words.
dofile(assert(arg[1], 'missing anti_advertising.lua'))

local allowed = {
	"Aldric, come with me", "welcome", "bring my brother some bread", "como estas?", "comida", "sobre el hombre",
	"a magnet", "planeta", "organize", "breakfast", "that was fast", "la duración dura", "are you online?",
	"bad karma", "happy holiday", "wait.come here", "ok. net worth", "",
}
local blocked = {
	"join myserver.com", "MyServer.COM!", "play at foo.com.br now", "foo.org", "foo.net:7171", "best.online",
	"http://foo.example", "https://foo.example", "www.foo.example", "CAFÉ.COM", "café.com", "foo.ddns.net", "foo.sytes.net",
	"come to rubinot", "Aurera is better", "arcana nemesis!",
}

for _, text in ipairs(allowed) do
	assert(checkMessage(text, false) == false, "must be allowed: " .. text)
end
for _, text in ipairs(blocked) do
	local isBlocked, notice = checkMessage(text, false)
	assert(isBlocked == true and type(notice) == "string" and notice ~= "", "must be blocked: " .. text)
	assert(checkMessage(text, true) == false, "staff is not filtered: " .. text)
end
print("anti_advertising: ok")
