CaveOfOrigin_B1F_MapScripts::
	.byte 0

CaveOfOrigin_B1F_EventScript_Wallace::
	lock
	faceplayer
	msgbox CaveOfOrigin_B1F_Text_WallaceStory, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 60
	playse SE_PIN
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_Delay48
	waitmovement 0
	delay 30
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox CaveOfOrigin_B1F_Text_MeetMeAtSkyPillar, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	fadescreenspeed FADE_TO_BLACK, 4
	setflag FLAG_WALLACE_GOES_TO_SKY_PILLAR
	setvar VAR_SOOTOPOLIS_CITY_STATE, 3
	removeobject LOCALID_CAVE_OF_ORIGIN_WALLACE
	clearflag FLAG_HIDE_SKY_PILLAR_WALLACE
	fadescreen FADE_FROM_BLACK
	release
	end

CaveOfOrigin_B1F_Text_WallaceStory:
	.string "Ah, so you are {PLAYER}{KUN}?\n"
	.string "I've heard tales of your exploits.\p"
	.string "My name is WALLACE.\n"
	.string "I am the GYM LEADER of SOOTOPOLIS.\p"
	.string "Protecting this city and the CAVE OF\n"
	.string "ORIGIN is also my duty.\p"
	.string "… … … … … …\n"
	.string "… … … … … …\p"
	.string "GROUDON and KYOGRE, the two POKéMON\n"
	.string "wreaking havoc here, are considered\l"
	.string "to be super-ancient POKéMON.\p"
	.string "But there aren't just two super-\n"
	.string "ancient POKéMON.\p"
	.string "The carvings in this cave speak of\n"
	.string "one more. Its name is RAYQUAZA.\p"
	.string "It's said that it was RAYQUAZA that\n"
	.string "becalmed the two combatants in\l"
	.string "the distant past.\p"
	.string "I came to read the carvings again, to\n"
	.string "learn where RAYQUAZA might be.\p"
	.string "“It sleeps atop a tower that pierces\n"
	.string "the heavens…”$"

CaveOfOrigin_B1F_Text_MeetMeAtSkyPillar:
	.string "WALLACE: A tower that pierces the\n"
	.string "heavens… The SKY PILLAR!\p"
	.string "That's it! It stands near ROUTE 131!\p"
	.string "Its door has long been locked, but\n"
	.string "the carvings tell me how to open it.\p"
	.string "{PLAYER}{KUN}, there's not a moment to lose!\p"
	.string "I'll go on ahead and open the door.\n"
	.string "Meet me at the SKY PILLAR!$"

