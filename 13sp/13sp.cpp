#include <iostream>
#include <Windows.h>
#include <stdio.h>
#include <iostream>
#include <string>
#include <conio.h>
#include <vector>
using namespace std;
struct Bayum {
	// 9млрд невозможно выиграть
	long health = 9000000;		 // здоровье
	int resist = 44;			 // сопротивление атакам
	int damage = 73843;			 // урон обычной атакой
	int specialDamage = 150000;	 // урон спецатакой
	int attackCooldown = 5;		 // время между обычными атаками (сек)
	int specialCooldown = 10;	 // время между спецатаками (сек)
};
struct Tank {
};
struct Player {
public:
	Player()
	{
		playerAlive = false;
	}
public:
	Player(int ID)
	{
		//1 Боец
		if (ID == 1)
		{
			classId = ID;

			playerAlive = true;

			health = 500000;		 // здоровье игрока
			damage = 12000 * 2;			 // урон обычной атакой
			specialDamage = 30000 * 2;  // урон спецприёмом (опционально)
			attackCooldown = 2;		 // время между обычными атаками (сек)
			specialCooldown = 5;	 // время между спецатаками (сек)
			defense = 20 * 2;			 // защита игрока (уменьшает урон босса)
			dodgeChance = 15 * 0.2;		 // шанс уклониться от атаки босса (%)
			TotalDamage = 0;
		}
		//2 Маг
		if (ID == 2)
		{
			classId = ID;
			playerAlive = true;

			health = 300000 ;		 // здоровье игрока
			damage = 12000 * 0.7;			 // урон обычной атакой
			specialDamage = 30000 * 2.5;   // урон спецприёмом (опционально)
			attackCooldown = 2;		 // время между обычными атаками (сек)
			specialCooldown = 7;	 // время между спецатаками (сек)
			defense = 20;			 // защита игрока (уменьшает урон босса)
			dodgeChance = 15;		 // шанс уклониться от атаки босса (%)
			name = "";			 // имя игрока (для логов)
			TotalDamage = 0;			 // имя игрока (для логов)
			TotalDamage = 0;
		}
		//3 Стрелок
		if (ID == 3)
		{
			classId = ID;
			playerAlive = true;

			health = 300000;		 // здоровье игрока
			damage = 12000 * 2;			 // урон обычной атакой
			specialDamage = 30000 * 2;  // урон спецприёмом (опционально)
			attackCooldown = 2 / 2;		 // время между обычными атаками (сек)
			specialCooldown = 5;	 // время между спецатаками (сек)
			defense = 20;			 // защита игрока (уменьшает урон босса)
			dodgeChance = 15;		 // шанс уклониться от атаки босса (%)
			TotalDamage = 0;
		}
		//4 Убийца
		if (ID == 4)
		{
			classId = ID;
			playerAlive = true;

			health = 300000 ;		 // здоровье игрока
			damage = 12000 * 2;			 // урон обычной атакой
			specialDamage = 30000 * 5;  // урон спецприёмом (опционально)
			attackCooldown = 2;		 // время между обычными атаками (сек)
			specialCooldown = 5;	 // время между спецатаками (сек)
			defense = 20;			 // защита игрока (уменьшает урон босса)
			dodgeChance = 15 * 2;		 // шанс уклониться от атаки босса (%)
			TotalDamage = 0;
		}
		//5 Танк
		if (ID == 5)
		{
			classId = ID;
			playerAlive = true;

			health = 500000;		 // здоровье игрока
			damage = 12000 * 0.2;			 // урон обычной атакой
			specialDamage = 30000 * 0.2;  // урон спецприёмом (опционально)
			attackCooldown = 2;		 // время между обычными атаками (сек)
			specialCooldown = 5;	 // время между спецатаками (сек)
			defense = 20 * 4;			 // защита игрока (уменьшает урон босса)
			dodgeChance = 15 * 0;		 // шанс уклониться от атаки босса (%)
			TotalDamage = 0;
		}
		//6 Поддержка (хилер)
		if (ID == 6)
		{
			classId = ID;
			playerAlive = true;

			health = 500000;		 // здоровье игрока
			damage = 12000 * 0.2;			 // урон обычной атакой
			specialDamage = 50000;  // урон спецприёмом (опционально)
			attackCooldown = 2;		 // время между обычными атаками (сек)
			specialCooldown = 16;	 // время между спецатаками (сек)
			defense = 20 * 0.8;			 // защита игрока (уменьшает урон босса)
			dodgeChance = 15;		 // шанс уклониться от атаки босса (%)
			TotalDamage = 0;
		}
	}
	int classId;
	long health;		 // здоровье игрока
	int damage;			 // урон обычной атакой
	int specialDamage;   // урон спецприёмом (опционально)
	int attackCooldown;		 // время между обычными атаками (сек)
	int specialCooldown;	 // время между спецатаками (сек)
	int defense;			 // защита игрока (уменьшает урон босса)
	int dodgeChance;		 // шанс уклониться от атаки босса (%)
	string name;			 // имя игрока (для логов)
	long TotalDamage;		 // общий урон
	bool playerAlive;
};

// Global
CRITICAL_SECTION cs;
//Player* players [10];
Player players[10];
HANDLE hPlayerTurn;
HANDLE hBossSpecialAttack;
HANDLE hGameRunning;
int playersCount;
int playersAlive;
HANDLE eventBoss;
Bayum boss;
HANDLE hConsole;
string names[10]{
	"Rahmon",
	"Sherozi",
	"Sino",
	"Rudaki",
	"Firdavsi",
	"Shohtemur",
	"Ayni",
	"Sherali",
	"Tursunzoda",
	"Jomi"
};

DWORD WINAPI PlayerThread(LPVOID param) {
	int id = (int)(uintptr_t)param;
	srand(time_t(id));
	DWORD lastAttack = GetTickCount64();
	DWORD lastSpecial = GetTickCount64();
	string playerClass = players[id].classId == 1 ? "Боец" : players[id].classId == 2 ? "Маг" : players[id].classId == 3 ? "Стрелок" : players[id].classId == 4 ? "Убийца" : "Танк";
	while (true) {
		EnterCriticalSection(&cs);
		if (players[id].health <= 0 || boss.health <= 0) {
			LeaveCriticalSection(&cs);
			break;
		}
		LeaveCriticalSection(&cs);
		DWORD res = WaitForSingleObject(hPlayerTurn, 100);
		if (res == WAIT_OBJECT_0) {
			DWORD now = GetTickCount64();
			bool acted = false;

			EnterCriticalSection(&cs);
			if (boss.health > 0 && players[id].classId != 6) {
				if (now - lastAttack >= players[id].attackCooldown * 1000) {
					long dmg = players[id].damage * (100 - boss.resist) / 100;
					boss.health -= dmg;
					players[id].TotalDamage += dmg;
					cout << "[Игрок] " << playerClass << " " << players[id].name << " нанес урон Боссу на " << dmg << ". HP Босса: " << (boss.health > 0 ? boss.health : 0) << endl;
					lastAttack = now;
					acted = true;
				}
				else if (now - lastSpecial >= players[id].specialCooldown * 1000) {
					long dmg = players[id].specialDamage * (100 - boss.resist) / 100;
					boss.health -= dmg;
					players[id].TotalDamage += dmg;
					cout << "[СПЕЦ] " << playerClass << " " << players[id].name << " изпользовал супер удар: " << dmg << "!" << endl;
					lastSpecial = now;
					acted = true;
				}
			}
			else if (boss.health > 0 && players[id].classId == 6)
			{
				if (now - lastAttack >= players[id].attackCooldown * 1000) {
					long dmg = players[id].damage * (100 - boss.resist) / 100;
					boss.health -= dmg;
					players[id].TotalDamage += dmg;
					cout << "[Игрок] " << playerClass << " " << players[id].name << " нанес урон Боссу на " << dmg << ". HP Босса: " << (boss.health > 0 ? boss.health : 0) << endl;
					lastAttack = now;
					acted = true;
				}
				else if (now - lastSpecial >= players[id].specialCooldown * 1000) {
					int idHealablePlayers[2] = { 0,0 };

					for (int i = 0; i < 2; i++)
					{
						for (int y = 0; y < playersCount; y++)
						{
							if (players[y].health < players[idHealablePlayers[i]].health)
							{
								if (players[y].playerAlive && players[y].classId!=6)
								idHealablePlayers[i] = y;
							}
						}
						Player basePlayer = Player(players[idHealablePlayers[i]].classId);
						long heal = basePlayer.health * 0.2;
						players[idHealablePlayers[i]].health += heal;
						if (players[idHealablePlayers[i]].playerAlive)
						cout << "[СПЕЦ] Медик " << players[id].name << " изпользовал спец прием и вылечил +" << heal << "HP игроку:" << players[idHealablePlayers[i]].name << ". HP игрока:" << players[idHealablePlayers[i]].health << endl;
					}
					Player basePlayer = Player(players[id].classId);
					long heal = basePlayer.health * 0.2;
					players[id].health += heal;
					
					cout << "[СПЕЦ] Медик " << players[id].name << " изпользовал спец прием и вылечил себя на " << heal << "HP . HP игрока:" << players[id].health << endl;

					lastSpecial = now;
					acted = true;
				}
			}
			LeaveCriticalSection(&cs);

			SetEvent(hPlayerTurn);
			if (acted)
				Sleep(50);

			if (WaitForSingleObject(hBossSpecialAttack, 0) == WAIT_OBJECT_0) {
				EnterCriticalSection(&cs);
				if (players[id].health > 0) {
					if (rand() % 100 >= players[id].dodgeChance) {
						double multiplier = 1.0 - (0.05 * (playersAlive - 1));
						int dmg = (int)(boss.specialDamage * (multiplier < 0.5 ? 0.5 : multiplier));
						dmg = dmg * (100 - players[id].defense) / 100;

						players[id].health -= dmg;
						SetConsoleTextAttribute(hConsole, 12);
						cout << "!!! " << players[id].name << " получил массовую атаку -" << dmg << " HP." << (players[id].health >= 0 ? players[id].health : 0) << endl;
						SetConsoleTextAttribute(hConsole, 7);

						if (players[id].health <= 0)
						{
							playersAlive--;
							cout << "[GAME OVER] " << players[id].name << " погиб!" << endl;
							players[id].playerAlive = false;
						}
					}
					else {
						SetConsoleTextAttribute(hConsole, 14);
						cout << "[УКЛОН] " << players[id].name << " избежал атаки!" << endl;
						SetConsoleTextAttribute(hConsole, 7);
					}
				}
				LeaveCriticalSection(&cs);

				while (WaitForSingleObject(hBossSpecialAttack, 0) == WAIT_OBJECT_0) Sleep(10);
			}
		}
	}
	return 0;
}
DWORD WINAPI BossThread(LPVOID param)
{
	DWORD lastAttack = GetTickCount64();
	DWORD lastSpecial = GetTickCount64();

	while (true) {
		EnterCriticalSection(&cs);
		if (boss.health <= 0 || playersAlive <= 0) {
			LeaveCriticalSection(&cs);
			break;
		}
		LeaveCriticalSection(&cs);

		DWORD now = GetTickCount64();

		if (now - lastAttack >= boss.attackCooldown * 1000) {
			EnterCriticalSection(&cs);
			int target = -1;
			int attempts = 0;
			for (int i = 0; i < playersCount; i++)
			{
				if (players[i].classId == 5 && players[i].playerAlive)
					target = i;
			}
			if (target ==-1)
			{
				while (target == -1 && attempts < 50) {
					int r = rand() % playersCount;
					if (players[r].health > 0) target = r;
					attempts++;
				}
			}

			if (target != -1) {
				if (rand() % 100 >= players[target].dodgeChance) {
					int dmg = boss.damage * (100 - players[target].defense) / 100;
					players[target].health -= dmg;
					SetConsoleTextAttribute(hConsole, 12);
					cout << ">>> [БОСС] Ударил " << players[target].name << " на " << dmg << ". HP: " << (players[target].health > 0 ? players[target].health : 0) << endl;
					SetConsoleTextAttribute(hConsole, 7);
					if (players[target].health <= 0)
					{
						playersAlive--;
						cout << "[GAME OVER] " << players[target].name << " погиб!" << endl;
						players[target].playerAlive = false;
					}
				}
				else {
					SetConsoleTextAttribute(hConsole, 6);
					cout << ">>> [БОСС] Промахнулся по " << players[target].name << "!" << endl;
					SetConsoleTextAttribute(hConsole, 7);
				}
			}
			lastAttack = now;
			LeaveCriticalSection(&cs);
		}

		if (now - lastSpecial >= boss.specialCooldown * 1000) {
			SetConsoleTextAttribute(hConsole, 13);
			cout << "\n>>>---------БОСС ГОТОВИТ УЛЬТИМЕЙТ!---------<<<\n" << endl;
			SetConsoleTextAttribute(hConsole, 7);

			SetEvent(hBossSpecialAttack);
			Sleep(200);
			ResetEvent(hBossSpecialAttack);

			lastSpecial = now;
		}
		Sleep(10);
	}
	SetEvent(hGameRunning);
	return 0;
}
int main()
{
	InitializeCriticalSection(&cs);
	setlocale(0, "RUS");
	hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	vector<HANDLE> hThreads;
	hPlayerTurn = CreateEvent(NULL, FALSE, TRUE, NULL);
	hBossSpecialAttack = CreateEvent(NULL, TRUE, FALSE, NULL);
	hGameRunning = CreateEvent(NULL, TRUE, FALSE, NULL);

	do
	{
		cout << "Выберите количество игрков: ";
		cin >> playersCount;
		if (playersCount > 10 || playersCount < 1)
		{
			cout << "Количество игроков 1-10:";
		}
	} while (playersCount > 10 || playersCount < 1);
	playersAlive = playersCount;

	cout << "Press any key to start..." << endl;
	_getch();
	int classId = 1;
	for (int i = 0; i < playersCount; i++)
	{
		players[i] = Player(classId);
		++classId;
		players[i].name = names[i];
		hThreads.push_back(CreateThread(NULL, 0, PlayerThread, (LPVOID)(uintptr_t)i, 0, NULL));
		if (classId == 7)
		{
			classId = 1;
		}
	}
	hThreads.push_back(CreateThread(NULL, 0, BossThread, NULL, 0, NULL));

	WaitForSingleObject(hGameRunning, INFINITE);
	cout << "Живых игроков: " << playersAlive << endl;
	cout << "\n\n" << endl;
	if (boss.health <= 0)
		cout << "ПОБЕДА ИГРОКОВ!" << endl;
	else
		cout << "БОСС ВСЕХ УНИЧТОЖИЛ!" << endl;

	SetConsoleTextAttribute(hConsole, 7);
	for (int i = 0; i < playersCount - 1; i++) {
		for (int j = 0; j < playersCount - i - 1; j++) {
			if (players[j].TotalDamage < players[j + 1].TotalDamage) {
				swap(players[j], players[j + 1]);
			}
		}
	}

	cout << "Топ игроков по количеству урона:\n";
	cout << "1. " << players[0].name << " нанёс - " << players[0].TotalDamage << endl;
	if (playersCount > 1)
		cout << "2. " << players[1].name << " нанёс - " << players[1].TotalDamage << endl;
	if (playersCount > 2)
		cout << "3. " << players[2].name << " нанёс - " << players[2].TotalDamage << endl;

	WaitForMultipleObjects(hThreads.size(), hThreads.data(), TRUE, INFINITE);
	for (int i = 0; i < hThreads.size(); i++)
	{
		CloseHandle(hThreads[i]);
	}
	///////////////////////////////
	DeleteCriticalSection(&cs);
	return 0;
}