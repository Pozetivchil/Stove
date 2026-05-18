#include <conio.h>
#include <stdio.h>

enum lamp { on, off };
enum door { opened, closed };
enum power { yes, no };

class stove
{
	lamp  curr_lamp;
	door  curr_door;
	power curr_power;
	int   time;

	void take_door(void);
	void take_button(void);
	void ready(void);

public:
	stove();
	void Run();
};

stove::stove()
{
	curr_lamp = off;
	curr_door = closed;
	curr_power = no;
	time = -1;
}

void stove::take_door(void)
{
	if (curr_door == opened)
	{
		curr_door = closed;
		// Лампа горит только если питание включено
		curr_lamp = (curr_power == yes) ? on : off;
		printf("Дверь закрыта\n");
	}
	else
	{
		curr_door = opened;
		curr_lamp = on;   // лампа всегда горит при открытой двери
		time = -1;
		printf("Дверь открыта\n");
		if (curr_power == yes)
			printf("Процесс прерван\n");
		curr_power = no;
	}
	return;
}

void stove::take_button(void)
{
	if (curr_door == opened)
		printf("No effect\n");
	else
	{
		if (curr_power == yes)
		{
			time += 60;
			printf("Вам добавлена минута\n");
		}
		else
		{
			curr_power = yes;
			curr_lamp = on;
			time = 60;
			printf("Начало приготовления пищи\n");
		}
	}
	return;
}

void stove::ready(void)
{
	curr_power = no;
	curr_lamp = off;
	time = -1;
	printf("\a");
	printf("Пища готова\n");
	return;
}

void stove::Run(void)
{
	int i, flag = 0;
	while (flag != 1)
	{
		while (!_kbhit() && time > 0)
			time--;
		if (time == 0) ready();
		i = _getch();
		switch (i)
		{
		case 98:  take_button(); break;
		case 100: take_door();   break;
		case 27:  flag = 1;      break;
		}
		fflush(stdin);
	}
	return;
}