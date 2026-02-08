# Unofficial Source 2013 port of the popular Half-Life 2 beta-themed mod, Missing Information.

GitHub mirror of this repository:

https://www.moddb.com/mods/missing-information-source-2013-port/downloads/m-i-source-2013-port-source-code

Original text: 

Source code of "Missing Information - Source 2013 Port".

Horrible source code of my port of Missing Information on Source 2013.
1.3b Code

If you find something in the code that i didn't give credit to, please let me know.

COMPILE IT AS AN EPISODIC PROJECT
File to include/remove from the project:

-Include folders named "missingInfo" in the server and client project
-In the episodic server folder, remove vehicle_jeep_episodic.cpp and .h

-In the hl2 server folder, include the following files:
_vehicle_jeep.cpp
_extinguisherjet.cpp and .h (and also c_extinguisher.cpp in the client hl2 folder)
_grenade_homer.cpp and .h
_grenade_molotov.cpp and .h
_grenade_satchel.cpp and .h
_grenade_tripmine.cpp and .h
_weapon_ar1.cpp
_weapon_extinguisher.cpp
_weapon_irifle.cpp
_weapon_molotov.cpp and .h
_weapon_slam.cpp and .h
_weapon_smg2.cpp
_weapon_sniperrifle.cpp
_physgun.cpp (directly in the server folder and c_weapon_gravitygun.cpp in the hl2 client folder)