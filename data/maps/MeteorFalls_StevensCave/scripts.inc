MeteorFalls_StevensCave_MapScripts::
	.byte 0

MeteorFalls_StevensCave_EventScript_Lance::
	lock
	goto_if_set FLAG_DEFEATED_METEOR_FALLS_LANCE, MeteorFalls_StevensCave_EventScript_Defeated
	waitse
	playse SE_PIN
	applymovement LOCALID_METEOR_FALLS_LANCE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_LANCE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_LANCE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_LanceIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_LANCE, MeteorFalls_StevensCave_Text_LanceDefeat
	setflag FLAG_DEFEATED_METEOR_FALLS_LANCE
	msgbox MeteorFalls_StevensCave_Text_LancePostBattle, MSGBOX_DEFAULT
	goto MeteorFalls_StevensCave_EventScript_DracoMeteorTutor
	end

MeteorFalls_StevensCave_EventScript_Defeated::
	applymovement LOCALID_METEOR_FALLS_LANCE, Common_Movement_FacePlayer
	waitmovement 0
	goto MeteorFalls_StevensCave_EventScript_DracoMeteorTutor
	end

MeteorFalls_StevensCave_EventScript_DracoMeteorTutor::
	move_tutor MOVE_DRACO_METEOR, MeteorFalls_StevensCave_Text_DracoMeteorTeach, MeteorFalls_StevensCave_Text_DracoMeteorWhichMon, MeteorFalls_StevensCave_EventScript_DracoMeteorDeclined, MeteorFalls_StevensCave_EventScript_DracoMeteorTaught
	end

MeteorFalls_StevensCave_EventScript_DracoMeteorDeclined::
	msgbox MeteorFalls_StevensCave_Text_DracoMeteorDeclined, MSGBOX_DEFAULT
	release
	end

MeteorFalls_StevensCave_EventScript_DracoMeteorTaught::
	msgbox MeteorFalls_StevensCave_Text_DracoMeteorTaught, MSGBOX_DEFAULT
	release
	end

MeteorFalls_StevensCave_Text_LanceIntro:
	.string "…So someone has made it this far.\p"
	.string "I am LANCE, a DRAGON-type master\n"
	.string "from the distant JOHTO region.\p"
	.string "Long ago, meteorites rained down\n"
	.string "upon these falls.\p"
	.string "Their power still lingers here, and\n"
	.string "it stirs the hearts of DRAGONS.\p"
	.string "That is why I came to HOENN to train.\p"
	.string "You have the eyes of a TRAINER who\n"
	.string "trusts their POKéMON completely.\p"
	.string "I need no other reason to battle.\n"
	.string "Face the might of my DRAGONS!$"

MeteorFalls_StevensCave_Text_LanceDefeat:
	.string "Magnificent! My DRAGONS and I have\n"
	.string "been overcome!$"

MeteorFalls_StevensCave_Text_LancePostBattle:
	.string "LANCE: It has been a long time since\n"
	.string "a battle made my heart race so.\p"
	.string "DRAGONS are proud POKéMON. They lend\n"
	.string "their strength only to the worthy.\p"
	.string "You have shown me that you are.\p"
	.string "So I shall share with you what my\n"
	.string "DRAGONS and I have mastered here.$"

MeteorFalls_StevensCave_Text_DracoMeteorTeach:
	.string "LANCE: DRACO METEOR…\p"
	.string "It calls down meteors from the heavens.\n"
	.string "It is the ultimate DRAGON-type move.\p"
	.string "Shall I teach it to one of your\n"
	.string "DRAGONS?$"

MeteorFalls_StevensCave_Text_DracoMeteorWhichMon:
	.string "LANCE: Which of your DRAGONS shall\n"
	.string "learn DRACO METEOR?$"

MeteorFalls_StevensCave_Text_DracoMeteorDeclined:
	.string "LANCE: I see.\p"
	.string "I will be training here. Return\n"
	.string "whenever your DRAGONS are ready.$"

MeteorFalls_StevensCave_Text_DracoMeteorTaught:
	.string "LANCE: Splendid! The stars themselves\n"
	.string "now answer to your DRAGON.\p"
	.string "Bring me another whenever you wish.$"
