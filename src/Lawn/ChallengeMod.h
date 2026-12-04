// ChallengeMod.h — PvZ Challenge Mod (ban kho ban da can bang tay)
// Toan bo so lieu + hanh vi bien the zombie / cay dac biet goi o day.
// File nay duoc include boi Zombie.cpp / Plant.cpp / Board.cpp / Projectile.cpp
// Luu y: cac field runtime mChallenge* KHONG duoc serialize trong SaveGame
// (load game se reset ve 0 — chap nhan duoc cho ban mod).
#pragma once
#include <cstdlib>
#include <cmath>
#include <cstdint>

// ---- Zombie: loai bien the (mChallengeN) ----
enum ChallengeZombieMark : int32_t
{
	CHALLENGE_MARK_NONE = 0,
	// ZOMBIE_NORMAL + variant
	CHALLENGE_MARK_BLACK = 1,          // den: 570 mau, xuyen cay, an nhanh
	CHALLENGE_MARK_GRAVESEED = 2,      // hinh cay an mo: nhanh hon co, an cay thi chet + de lai mo, chet co ti le de trung
	// ZOMBIE_NEWSPAPER + variant
	CHALLENGE_MARK_MAD = 1,            // dien: 400 mau, toc 2x, nhan dame x2
	// ZOMBIE_FLAG + variant (random 50/50)
	CHALLENGE_MARK_ARROW = 1,          // mui ten: day cay luc spawn
	CHALLENGE_MARK_CALLER = 2,         // goi du: tu spawn bungee wave
	// ZOMBIE_TRAFFIC_CONE + variant (random 3 loai)
	CHALLENGE_MARK_KAMIKAZE = 1,       // dau cat co: one-shot 1 cay roi tu chet
	CHALLENGE_MARK_ICE = 2,            // den duong bang: tank cham
	CHALLENGE_MARK_SPEAKER = 3,        // dau loa: khac lua 3x3
	// ZOMBIE_PAIL: base = healer; + variant (random 50/50)
	CHALLENGE_MARK_REDEYE = 1,         // mat do: tank + hut dame + chan shock
	CHALLENGE_MARK_GOLD = 2,           // vang: chuyen dame + bat tu khi con dan
	CHALLENGE_MARK_POLEHEAL = 3,       // v20: xo gay sao: dung cot 7 hoi 3%/5s
	// ZOMBIE_POLEVAULTER + variant
	CHALLENGE_MARK_BLACKVAULT = 1,     // sao den: nhay 2 lan, keo dan theo
	CHALLENGE_MARK_REDEYE_VAULT = 2,   // mat do: spawn nhay ngay, bay keo ca dan truot theo, chet 25% hoi sinh nhay lai
	CHALLENGE_MARK_FIREVAULT = 3,      // v21: sao lua: nhay 1 lan, dot chay cay bi nhay qua (180 dame + lua), huy hieu ot
	// ZOMBIE_POGO + variant
	CHALLENGE_MARK_POGO_STEAL = 1,     // v21: trom sun: moi lan nhay qua cay trom 25 sun, toi da 3 lan roi an nhu thuong
	// ZOMBIE_YETI (su kien dem)
	CHALLENGE_MARK_YETI_EVENT = 1,     // v21: yeti thuong lon: dem dem spawn 1 con, ha trong 20s +1000 sun, het gio tu bien mat
	// ZOMBIE_NEWSPAPER bien the 2
	CHALLENGE_MARK_POISON = 2,            // doc: rut sun + goi du + mo khi rach bao
	// ZOMBIE_BUNGEE bien the (v27)
	CHALLENGE_MARK_BUNGEE_TANK = 1,       // v27: du day tank: mau x3 + buff dame toan map +50%
	// ZOMBIE_CATAPULT bien the (v27)
	CHALLENGE_MARK_CATAPULT_MARIGOLD = 1, // v27: dau van tho: nem xuyen o du
	// ZOMBIE_GARGANTUAR bien the (v27)
	CHALLENGE_MARK_GARGA_DIAMOND = 1,     // v27: dau kim cuong: mau x3
	// ZOMBIE_FLAG bien the 3
	CHALLENGE_MARK_PEAHEAD = 3,           // dau peashooter: ban dan lua + aura 10%
	// ZOMBIE_DANCER + variant
	CHALLENGE_MARK_DANCER_ICE = 1,        // dau bang: giua san + cot nhay + bang cay
	CHALLENGE_MARK_DANCER_GRAVE = 2,      // hinh mo: +50% toc dan + xoa hieu ung + tu mien khong 5s, goi he + 2 he no ngay
	CHALLENGE_MARK_DANCER_WHITE = 3,      // toc mai trang: goi 1 dot mo troi len
	// ZOMBIE_BACKUP_DANCER + variant
	CHALLENGE_MARK_BOMB = 1,              // bom: chet no 3x3 diet cay
	CHALLENGE_MARK_BACKUP_HEAL = 2,       // hoi phuc: dung im hoi 2%/s cho mua
	// ZOMBIE_FOOTBALL + variant
	CHALLENGE_MARK_COIN = 1,              // dau xu: an xa 2 o + di xuyen cay gan
	CHALLENGE_MARK_RAM = 2,               // v24: BO HUC: moi 8s hut cay truoc mat lui 1 o ve phia nha + lao theo, met 2s
	// ZOMBIE_ZAMBONI + variant
	CHALLENGE_MARK_ZAMBONI_BLACK = 1,    // den: toc do ban tho + de 4 o + chi rai/may cat co can duoc
	CHALLENGE_MARK_ZAMBONI_ICE = 2,      // dau nam bang: spawn dong bang cay 3x5
	// ZOMBIE_SNORKEL + variant
	CHALLENGE_MARK_SNORKEL_GRAVE = 1,    // tho lan: spawn goi 7 mo
	CHALLENGE_MARK_SNORKEL_GRAVEHEAD = 2,// dau mo: 1 mau + 15 mo + mo lien tuc goi
	// ZOMBIE_DOLPHIN_RIDER + variant
	CHALLENGE_MARK_DOLPHIN_CLEAR = 1,    // ca heo: spawn xoa sach dan
	CHALLENGE_MARK_DOLPHIN_PEAHEAD = 2,  // dau peashooter: spawn goi 5 con
};

// ---- Dac ta che do thuong (thay doi o day de can bang lai) ----
namespace ChallengeTune
{
	// Zombie
	constexpr int BLACK_BODY = 570;
	constexpr float BLACK_SPEED = 1.15f;
	constexpr int BLACK_PIERCE_DMG = 8;        // dame/tick khi di xuyen (300 mau ~ 37 tick)
	constexpr int MAD_BODY = 400;
	constexpr float MAD_SPEED = 2.0f;
	constexpr int FLAG_BODY = 2000;
	constexpr int KAMIKAZE_HELM = 200;
	constexpr float KAMIKAZE_SPEED = 3.5f;
	constexpr int ICE_BODY = 800;
	constexpr int ICE_HELM = 1000;
	constexpr float ICE_SPEED = 0.45f;
	constexpr int SPEAKER_BODY = 500;
	constexpr int SPEAKER_HELM = 500;
	constexpr int SPEAKER_DMG = 80;
	constexpr int SPEAKER_PERIOD = 800;        // 8s
	constexpr int HEALER_BODY = 2000;
	constexpr int HEALER_HELM = 4000;
	constexpr int HEALER_PERIOD = 500;         // 5s
	constexpr int HEALER_PCT = 3;
	constexpr int REDEYE_BODY = 4000;
	constexpr int REDEYE_HELM = 3000;
	constexpr int REDEYE_PERIOD = 1000;        // 10s
	constexpr int REDEYE_PCT = 5;
	constexpr int REDEYE_SHOCK_CAP = 500;      // toi da 500 dame/hit
	constexpr int REDEYE_SHOCK_WINDOW = 200;   // 2s
	constexpr int GOLD_BODY = 1000;
	constexpr int GOLD_HELM = 1500;
	constexpr int POLE_BODY = 400;
	constexpr int POLE_BLACK_BODY = 1200;
	constexpr float POLE_DRAG = 240.0f;        // 3 o
	constexpr float POLE_BLACK_DRAG1 = 160.0f;
	constexpr float POLE_BLACK_DRAG2 = 80.0f;

	// Cay
	constexpr int PEA_DMG = 25;
	constexpr int PEA_KNOCK_PCT = 10;          // v17: 15->10 (pea 1+2 nong spam knock gay dung hinh)
	constexpr float PEA_KNOCK_PX = 10.0f;      // v17: 15->10 (day nhe hon)
	constexpr int PEA_KNOCK_CD = 45;           // v17: knock xong mien 0.45s (chung CD voi stun)
	constexpr int PEA_STUN_PCT = 5;            // giu 5%
	constexpr int PEA_STUN_TICKS = 30;         // choang 0.3s
	constexpr int PEA_DEATHSPAWN_PCT = 30;
	constexpr float PUFF_KNOCK_PX = 80.0f;      // nam lun ban day lui 1 o
	constexpr int PEA_SPAWN_HP = 250;          // zombie dau sinh ra heu yeu
	constexpr int SUN_TRICKLE_TICKS = 100;     // 1s
	constexpr int SUN_TRICKLE_AMOUNT = 2;      // +2 sun/s (skill sunflower da bo theo yeu cau user)
	constexpr int SUN_TRICKLE_BONUS = 10;      // noi tai 5 cay: +10 sun/s khi du 5 cay cung hang/cot
	constexpr int SUN_LINE_COUNT = 5;          // nguong kich hoat noi tai sunflower
	constexpr int CHERRY_DMG = 1800;
	constexpr int CHERRY_RADIUS = 150;         // 3x3
	constexpr int POTATO_RADIUS = 115;         // 3x3
	constexpr int CHOMPER_STUN_TICKS = 75;     // 0.75s
	constexpr int WALLNUT_PUSH_PX = 160;       // 2 o luc trong
	constexpr int WALLNUT_EAT_PUSH_PX = 80;    // 1 o
	constexpr int WALLNUT_EAT_PUSH_CD = 800;   // 8s
	constexpr int WALLNUT_REGEN_DELAY = 1000;  // 10s
	constexpr int WALLNUT_SHOCK_CAP = 400;
	constexpr int SHOVEL_REFUND_PCT = 50;

	// Toc do co bien thien (nhan Rand 0.92-1.08 khi ap)
	constexpr int VARIANT_RATE_PCT = 60;       // 60% bien di / 40% goc
	constexpr int FLAG_VARIANT_RATE_PCT = 100; // co: luon ra bien the (user bao ti le thap)
	constexpr int POISON_SPD_X100 = 45;        // doc: 0.45 (neff tu 0.55)
	constexpr int PEAHEAD_PERIOD = 300;        // 3s ban 1 dot lua
	constexpr int PEAHEAD_DMG = 60;            // dame lua / cay
	constexpr int FOOTBALL_SUMMON_PCT = 40;    // ti le goi bien di khi an cay
	constexpr int COIN_RANGED_PERIOD = 180;    // 1.8s an xa 1 lan
	constexpr int COIN_RANGED_DMG = 1000;      // dame an xa
	constexpr int MAD_ENRAGE_SPD_X100 = 100;   // dien rach bao: 1.0 (neff tu 1.2)
	constexpr int MAD_ENRAGE_SHOCK = 2000;     // cay >2000 mau bi tru 2000
	constexpr int POISON_DRAIN_TICKS = 100;    // 1s rut 1 lan
	constexpr int POISON_DRAIN_SUN = 2;        // rut 2 sun (neff tu 3: ChatGPT thua 10+ tran 1-1)
	constexpr int POISON_TEAR_SUN = 300;       // rach bao tru 300 sun (neff tu 500)
	constexpr int FUME_KILL_BONUS = 8;         // moi kill +8 dame
	constexpr int FUME_BONUS_CAP = 80;         // toi da +80
	constexpr int SCAREDY_HP = 1200;           // mau nhat
	constexpr int SCAREDY_STUN_PULSE = 10;     // moi 10 tick gay choang 1 lan
	constexpr int SCAREDY_STUN_TICKS = 10;     // choang 0.1s
	constexpr int SCAREDY_STUN_DMG = 25;       // gay choang kem 25 dame (neff dancer 2-10)
	constexpr int ICESHROOM_DMG = 400;         // dame nam bang (buff tu 230)
	constexpr int ICESHROOM_FREEZE = 1500;     // dong bang 15s (buff +50%)
	constexpr int ICESHROOM_SLOW = 3000;       // cham 30s (buff +50%)
	constexpr int DOOM_DMG = 3600;             // dame doom gap doi
	constexpr int DAY_GRAVES = 5;              // so mo moc them ban ngay

	// Toc do tuyet doi cho bien the (ap o cuoi PickRandomSpeed de khong bi reset)
	constexpr float BLACK_SPD = 0.62f;         // den: rat nhanh
	constexpr float GRAVESEED_SPD = 0.70f;     // hinh an mo: nhanh hon ca co
	constexpr int GRAVESEED_SPAWN_PCT = 30;    // chet 30% de trung ban sao
	constexpr float REDEYE_VAULT_SLIDE = 1.5f;  // mat do bay: ca dan truot theo moi tick
	constexpr int REDEYE_VAULT_REVIVE_PCT = 25;// chet 25% hoi sinh nhay lai (khong gioi han)
	constexpr int DANCER_GRAVE_IMMUNE = 500;   // tu mien khong 5s
	constexpr int DANCER_WHITE_GRAVES = 5;      // toc trang goi 5 mo
	constexpr int CHOMPER_BITE_DMG = 300;      // can (khong nuot): 300 dame
	constexpr float CHOMPER_KNOCK_PX = 60.0f;  // can day lui
	constexpr int WALLNUT_DEATH_DMG = 400;     // oc cho chet: 400 dame toan map
	constexpr int WALLNUT_DEATH_STUN = 200;    // + choang toan map 2s
	constexpr float MAD_SPD = 0.85f;           // dien: cuc nhanh (neff tu 0.95)
	constexpr float FLAG_SPD = 0.55f;          // co + bien the: nhanh
	constexpr float KAMIKAZE_SPD = 1.05f;      // dau cat co: sieu nhanh
	constexpr float ICE_SPD = 0.16f;           // den bang: cham (tank)
	constexpr float SPEAKER_SPD = 0.30f;       // dau loa
	constexpr float TANK_SPD = 0.30f;          // xo (healer/do/vang)
	constexpr float BLACKVAULT_SPD = 0.55f;    // sao den

	// Co goi du
	constexpr int CALLER_FIRST = 1800;         // 18s sau khi spawn goi dot 1
	constexpr int CALLER_PERIOD = 2500;        // lap lai moi 25s
	constexpr int CALLER_COUNT = 4;            // 1 bungee + 4 zombies

	// Den bang: vet bang chan trong cay
	// (BO: user yeu cau xoa ho - zombie den bang gio chi la tank cham, khong de vet nua)
	constexpr int ICE_TRAIL_PERIOD = 150;      // (khong dung nua)
	constexpr int ICE_TRAIL_COUNTER = 1500;    // (khong dung nua)

	// Bang chuyen adventure (1-10/2-10/3-5/3-10/4-10/5-5/5-10): chay nhanh gap 4 lan (v18, user yeu cau tang toc)
	constexpr int CONVEYOR_FAST_X100 = 10;     // v20: dem counter nhan 10% -> ra cay nhanh gap 10 (user: belt chua nhanh)
	// v19: game kho + nhanh hon (user: zombie it + cham nhu rua)
	constexpr int WAVE_POINTS_X100 = 150;      // diem zombie moi wave adventure x1.5 -> dong hon ~50%
	constexpr int GLOBAL_SPEED_X100 = 140;     // toc do di chuyen tat ca zombie x1.4 (tru boss/zamboni den)
	constexpr int FIRST_WAVE_TICKS = 1200;     // dot dau ra sau 12s (cu 18s)
	// v20: file fix cua user (10 muc)
	constexpr int BUNGEE_MIN_COL = 4;          // du day chi trom/tha tu cot 4 (o thu 5) tro ve phia zombie
	constexpr int FIREVAULT_BODY = 800;        // v21: sao lua mau
	constexpr int FIREVAULT_SPD_X100 = 55;     // v21: sao lua toc 0.55 (nhu sao den)
	constexpr int FIREVAULT_BURN_DMG = 180;    // v21: dot cay bi nhay qua (60 dame/s x 3s, don 1 lan)
	constexpr int POGO_STEAL_BODY = 900;       // v21: pogo trom mau
	constexpr int POGO_STEAL_SUN = 25;         // v21: trom 25 sun moi lan nhay qua cay
	constexpr int POGO_STEAL_MAX = 3;          // v21: trom toi da 3 lan roi an nhu thuong
	constexpr int YETI_BODY = 3000;            // v21: yeti su kien mau
	constexpr int YETI_SPD_X100 = 90;          // v21: yeti chay nhanh 0.9
	constexpr int YETI_TIMEOUT = 2000;         // v21: het 20s tu bien mat (khong thuong)
	constexpr int YETI_REWARD = 1000;          // v21: ha yeti +1000 sun
	constexpr int SPIKE_POP_MAX = 3;           // gai choc xe toi da 3 lan roi moi hong
	constexpr int FIREPEA_HP_PCT = 5;          // dan lua +5% mau toi da zombie
	constexpr int POLEHEAL_BODY = 2500;        // bien the xo gay sao: mau
	constexpr int POLEHEAL_HELM = 2500;        // giap
	constexpr int POLEHEAL_PERIOD = 500;       // hoi moi 5s
	constexpr int POLEHEAL_PCT = 3;            // hoi 3% moi lan
	constexpr int POLEHEAL_STOP_COL = 7;       // dung o cot 7 (o thu 2 tu phe zombie)

	// ---- Map be boi (y tuong ChatGPT, da can bang) ----
	// La beo: bat tu (tru xeng), gia 0, hoi 0
	constexpr int LILY_HP = 30000;             // coi nhu bat tu tru xeng
	// Bi dao: de 3x3 + choang + hat vang ra sau 3 o
	constexpr int SQUASH_DMG = 1800;
	constexpr int SQUASH_STUN_TICKS = 300;     // choang 3s
	constexpr float SQUASH_KNOCK_PX = 240.0f;  // hat lui 3 o
	// Rong bien: +100 sun moi lan keo
	constexpr int TANGLE_SUN = 100;
	// Dau 3 nong: dan xuyen toi da 3 con
	constexpr int THREEPEATER_PIERCE = 3;
	// Goc lua: aura 3x3 dot chay
	constexpr int TORCH_AURA_PERIOD = 100;      // moi 1s dot 1 lan
	constexpr int TORCH_AURA_DMG = 20;
	// Oc cho cao: trong gay choang 5s, bi an choang 0.75s, chet hoa bi dao
	constexpr int TALLNUT_PLANT_STUN = 500;    // 5s
	constexpr int TALLNUT_EAT_STUN = 75;        // 0.75s
	constexpr int TALLNUT_DEATH_DMG = 1800;    // dame bi dao khi chet
	// Ot: cham toan map 20s
	constexpr int JALAPENO_SLOW = 2000;
	// Rai (spikeweed): 25% choang / 25% day lui / 25% cham / 25% dong bang
	constexpr int SPIKE_STUN_TICKS = 75;        // choang 0.75s
	constexpr float SPIKE_KNOCK_PX = 40.0f;    // day lui nua o
	constexpr int SPIKE_CHILL_TICKS = 1000;    // cham 10s
	// Xe zamboni: de 4 o phia truoc
	constexpr int ZAMBONI_CRUSH_AHEAD = 4;
	constexpr float ZAMBONI_BLACK_SPD = 8.0f;  // toc do ban tho (~1s qua man hinh)
	// Dau nam bang: dong bang cay 3x5
	constexpr int ZAMBONI_ICE_FREEZE = 500;    // dung hinh 5s
	constexpr int ZAMBONI_ICE_SLOW = 1500;     // cham 15s
	// Tho lan: mo + goi lien tuc
	constexpr int SNORKEL_GRAVES = 7;
	constexpr int SNORKEL_GRAVEHEAD_GRAVES = 15;
	constexpr int SNORKEL_GRAVEHEAD_HP = 1;
	constexpr int SNORKEL_SUMMON_PERIOD = 1500;// moi 15s mo nha 1 con
	// Ca heo: bien the dau goi 5 con
	constexpr int DOLPHIN_SUMMON_COUNT = 5;

	// ---- Batch yeu cau moi (hh.md) ----
	constexpr int SUN_VALUE = 100;             // 1 mat troi = 100 sun
	constexpr int PLANTERN_SUN_PER_100 = 5;    // v22: den long +5 sun/s moi 100 sun trong bank (giua nguyen base PLANTERN_SUN)
	constexpr int LANTERN_BUFF_DIV = 2;        // v22: moc 1000/5000: tat ca cay +bank/2 mau (bank khong doi)
	constexpr int LANTERN_REVIVE_PCT = 50;     // v22: bank>6000: cay chet 50% hoi sinh ngay (tru xeng xuc)
	constexpr int LANTERN_REVIVE_HP_PCT = 50;  // v22: hoi sinh voi 50% mau toi da
	// v23: tuyet pea + thoi mien + duoc thuc tinh (user + cay bi mat)
	constexpr int HYPNO_HP = 600;              // nam thoi mien x2 mau (goc 300)
	constexpr int SNOWPEA_REFRESH = 5000;      // dau bang hoi chieu = nam bang (can bang voi sinh nam khi chet)
	constexpr int AWAKEN_TORCH_DMG = 60;       // duoc thuc tinh: aura 60 dame (goc 20)
	constexpr int AWAKEN_TORCH_PERIOD = 50;    // dot 2 lan/s (goc 1 lan/s)
	constexpr int AWAKEN_TORCH_RANGE = 2;      // aura 5x5 (goc 3x3)
	// v24: loai moi - Bo Huc + Oc Thep (user hoi co tao loai moi duoc khong)
	constexpr int RAM_BODY = 1500;             // bo huc mau
	constexpr int RAM_HELM = 1200;             // giap dau
	constexpr int RAM_PERIOD = 800;            // moi 8s huc 1 lan
	constexpr int RAM_TIRED = 200;             // huc xong met dung yen 2s
	constexpr int STEEL_WALLNUT_HP = 8000;     // oc thep 8000 mau (goc 4000)
	constexpr int STEEL_WALLNUT_BANK = 2000;    // trong oc khi bank>=2000 thi hoa thep
	constexpr int STEEL_THORN_DMG = 100;       // ke nao can oc thep bi phan 100 dame/can
	// v25: FLORENTINO - xo sat mua kiem (map 5+, tai dung rig polevaulter, khong art moi)
	constexpr int FLORENTINO_BODY = 4000;      // mau toi da
	constexpr int FLORENTINO_SPD_X100 = 42;    // 0.42 toc vua
	constexpr int FLORENTINO_POKE_DMG = 150;   // choc don
	constexpr int FLORENTINO_AOE_DMG = 300;    // mua dien rong 3x2
	constexpr int FLORENTINO_HEAL_PCT = 3;     // moi lan choc trung hoi 3% max
	constexpr int FLORENTINO_REDUCE_PCT = 25;  // dut tay (duoi 50%) giam 25% dame nhan
	constexpr int FLORENTINO_INVULN_TICKS = 150; // bat tu 1.5s o 20% mau (1 lan/man)
	constexpr int FLORENTINO_JUMP_CD = 500;    // 5s 1 vong choc + mua
	// v26: 8 mon user yeu cau (03/12)
	constexpr int CABBAGE_GLOBAL_DMG = 40;     // bap cai: moi trai no gay dame toan bo zombies
	constexpr int KERNEL_BUTTER_PCT = 95;      // bap: 95% nem bo, 5% nem bap ngo no toan map
	constexpr int BUTTER_AOE_TICKS = 1000;     // bo: choang 3x3 trong 10s
	constexpr int CORN_NUKE_DMG = 1800;        // bap ngo: no toan map
	constexpr int MARIGOLD_GIFT = 500;         // cuc van tho: trong xuong +500 sun roi bien mat
	constexpr int UMBRELLA_BOOST_PCT = 8;      // o du: moi lan chan duoc +8% toc ban toan san
	constexpr int UMBRELLA_BOOST_MAX = 8;      // tran 8 tang (nhanh qua loi game)
	constexpr int UMBRELLA_BOOST_MIN_RATE = 100; // toc ban khong nhanh hon 100 tick/lan
	constexpr int GARGA_BOMB_HP_PCT = 30;      // khong lo: duoi 30% mau nem 3 con nho no 3x3
	constexpr int BOSS_HP_X100 = 300;          // zomboss: mau x3 (trau nhat game)
	constexpr int SMALLSUN_VALUE = 50;
	constexpr int LARGESUN_VALUE = 200;
	constexpr int SILVER_VALUE = 2000;         // 1 bac = 2000$
	constexpr int GOLD_VALUE = 8000;           // 1 vang = 8000$
	constexpr int TWIN_NUKE_SUN = 200;         // twin: sun vuot 200 thi xa sun diet toan map
	constexpr int TWIN_BONUS_STEP = 400;       // cu 400 sun bank +1 mat troi san xuat
	constexpr int BLOVER_DMG = 1200;           // co 3 la: 1200 dame toan map
	constexpr int CACTUS_DMG = 800;            // xuong rong: 800 dame
	constexpr int CACTUS_PIERCE = 999;         // xuyen vo han (moi con dinh 1 lan)
	constexpr int SEASHROOM_CHILL = 1000;      // nam lun nuoc: dan cham 10s
	constexpr int CATTAIL_DMG = 99999;         // meo: one shoot
	constexpr int PLANTERN_SUN = 10;           // den long: +10 sun/s (v27: 5->10)
	constexpr int PLANTERN_SUN_STEP = 500;     // cu 500 sun bank +5 sun/s (khong gioi han)
	constexpr int PLANTERN_STUN = 500;         // cham la choang 5s + day 2 o
	constexpr float PLANTERN_PUSH_PX = 160.0f;  // day lui 2 o
	constexpr int PUMPKIN_GROW_X100 = 102;     // bi ngo + cay trong: +2% mau toi da moi giay
	constexpr int PUMPKIN_TAKE_X100 = 25;      // bi ngo chi nhan 25% dame (giam 75%)
	constexpr int PUMPKIN_MAX_HP = 1000000000; // tran tranh tran so
	constexpr int PLANTERN_GROW_X100 = 110;    // neu ben trong la den long: +10% moi 15s
	constexpr int PLANTERN_GROW_TICKS = 1500;
	constexpr int FLAG_SUN_DRAIN = 100;        // co bien the: tru 100 sun moi dot
	constexpr int FLAG_SUN_DRAIN_TICKS = 500;  // moi 5s tru 1 lan
	constexpr int FLAG_CRUSH_DMG = 1800;       // co bien the de chet cay truoc mat
	constexpr int SPLIT_EXTRA_PEAS = 6;        // dau truoc: them 6 vien (tong 7 nhu 3 nong)
	constexpr int SPLIT_BACK_DMG = 50;         // dau sau: dan lua +50 dame + xoa cham
	constexpr int STAR_HOMING_TICKS = 500;     // khe: dan tu duoi 5s
	constexpr int FUME_KNOCK_PX = 40;          // nam beo (fume) phun day lui nhe
	constexpr int SHROOM_STACK_BONUS = 2;      // nam lun/nuoc: +2 dame moi phat ban
	constexpr int SHROOM_STACK_CAP = 40;        // tran tich noi tai
	constexpr int PEA_STUN_IMMUNE = 150;       // pea gay choang xong mien 1.5s (chong khoa cung)
	constexpr int GRAVEBUSTER_EAT_TICKS = 250; // v17: an nhanh hon (cu 400 cung) de thay ro tren pool/suong/mai
	constexpr float GRAVEBUSTER_SCALE = 1.2f;  // v17: phong to 1.2x cho de thay map 3+
	constexpr int DAY_GRAVE_TRIES = 200;       // v17: thu 200 lan (cu 40) de du 5 mo tren pool co nuoc
	// ---- v27: batch 23 mon (uu.txt 04/12) ----
	constexpr int GARLIC_POISON_DMG = 40;        // toi: trong ra doc toan map 40 + 2% max
	constexpr int GARLIC_POISON_MAXPCT = 2;
	constexpr int BUNGEE_TANK_X100 = 300;        // du day tank: mau x3
	constexpr int BUNGEE_BUFF_X100 = 150;        // + buff dame can toan map x1.5
	constexpr int CATAPULT_VOLLEY = 7;           // bong ro: 7 qua/1 luot
	constexpr int CATAPULT_TOTAL = 21;           // 3 luot (7x3)
	constexpr int CATAPULT_DMG = 200;            // dame bong ro
	constexpr int GARGA_DIAMOND_X100 = 300;      // dau kim cuong: mau x3
	constexpr int GOLDMAG_PULSE = 1500;          // nam cham vang: 15s kich 1 lan
	constexpr int GOLDMAG_TEAM_HP_PCT = 20;      // team +20% mau toi da
	constexpr int GOLDMAG_ZOMBIE_MAX_PCT = 5;    // zombie -5% mau toi da moi lan
	constexpr int GOLDMAG_ZOMBIE_MAX_CAP = 20;   // tran -20%
	constexpr int RAIL_STACK_DMG = 15;           // rai sat: moi tang +15 dame (khong gioi han)
	constexpr int RAIL_CHILL = 200;              // + cham 2s
	constexpr int RAIL_FREEZE = 15;              // + dong bang ngan
	constexpr int FLORENTINO_THROW_DMG = 150;    // florentino: nem bong (skill rieng, tam xa)
	constexpr int FLORENTINO_THROW_CD = 400;     // 4s nem 1 bong
	constexpr int FLORENTINO_TELEPORT_CD = 50;   // 0.5s danh 1 don tele
	constexpr int FLORENTINO_WARN = 100;         // mua canh bao 1s
	constexpr int FLORENTINO_LIFESTEAL_PCT = 30; // <50% mau: hut them 30% dame gay ra
	constexpr int FLORENTINO_ENRAGE_SPD_X100 = 200; // <50% mau: toc +100%
	constexpr int IMITATER_COST_STEP = 5;        // sao chep: moi lan dung -5 sun
	constexpr int IMITATER_REFRESH_STEP = 250;   // -2.5s hoi
	constexpr int IMITATER_MIN_REFRESH = 100;    // tran hoi
	constexpr int WINTERMELON_REFRESH_CUT = 500; // dua bang: moi qua -5s hoi (tam thoi)
	constexpr int GIANT_GIFT_COUNT = 5;          // oc cho to: tao 5 cay ngau nhien
	constexpr int SPROUT_BUFF_TICKS = 1500;      // mam: buff tran toc ban 15s roi bien mat
	constexpr int MAP6_LEVEL_MIN = 51;           // map 6: level 51+ (mai ban dem)
	constexpr int MAP6_SPEED_X100 = 120;         // zombie map 6 +20% toc
	constexpr int MAP6_TINT_ALPHA = 90;          // map 6: do toi phu nen mai
	constexpr int MAP6_UNLOCK_COINS = 50000;     // v27b: ha boss ma co >= 50000 coin thi mo map 6 (thay vi ve 1)
	constexpr int MAP2_HP_X100 = 120;            // cay map 2 + nam cham: +20% mau
	constexpr int MAP2_REFRESH_X100 = 80;        // -20% hoi chieu
	constexpr int MAP2_DMG_X100 = 120;           // +20% dame
	// v28: 6 cay map 6
	constexpr int MOONFLOWER_SUN_COUNT = 3;      // hoa trang: 3 nang 25 = 75 sun/lan
	constexpr int MOONFLOWER_LANTERN_X100 = 80;  // canh den long: toc ra sun x0.8
	constexpr int ELECTRO_HP = 1200;             // toi dien: 1200 mau (chiu 3 don florentino)
	constexpr int ELECTRO_BITE_DMG = 40;         // moi nhat can: giat 40
	constexpr int ELECTRO_BITE_MAXPCT = 2;       // + 2% maxHP
	constexpr int ELECTRO_STUN_PCT = 20;         // 20% choang
	constexpr int ELECTRO_STUN_TICKS = 50;       // choang 0.5s
	constexpr int NIGHTNUT_HP = 5000;            // oc dem: 5000 mau
	constexpr int NIGHTNUT_THRESHOLD_PCT = 30;   // duoi 30% mau: cung 5s
	constexpr int NIGHTNUT_HARDEN_TICKS = 500;   // 5s cung
	constexpr int NIGHTNUT_REDUCE_PCT = 50;      // giam 50% dame nhan
	constexpr int CLUSTER_COUNT = 3;             // dua chum: 3 trai/lan
	constexpr int CLUSTER_CHILL = 200;           // moi trai lam cham 2s
	constexpr int LAZE_DMG = 40;                 // laze: 40 dame/muc tieu
	constexpr int LAZE_MAX_TARGETS = 3;          // xuyen toi da 3 con gan nhat
	constexpr int MOONFLOWER_COST = 3000;        // gia shop: hoa trang
	constexpr int ELECTRO_COST = 5000;           // gia shop: toi dien
	constexpr int NIGHTNUT_COST = 6000;          // gia shop: oc dem
	constexpr int CLUSTER_COST = 8000;           // gia shop: dua chum
	constexpr int LAZE_COST = 7000;              // gia shop: nam laze
	constexpr int MOONCOFFEE_COST = 5000;        // gia shop: ca phe trang
}
