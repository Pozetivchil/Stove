#include <iostream>
#include <string>

class ElectronicOven {
private:
	enum LampState { LAMP_OFF, LAMP_ON };
	enum PowerState { POWER_OFF, POWER_ON };
	enum DoorState { DOOR_CLOSED, DOOR_OPEN };

	LampState lamp;
	DoorState door;
	PowerState power;
	int timeLeft;

	void onDoorOpen() {
		door = DOOR_OPEN;
		lamp = LAMP_ON;
		if (power == POWER_ON) {
			power = POWER_OFF;
			timeLeft = 0;
			std::cout << "Процесс прерван — дверь открыта. Время сброшено.\n";
		}
		std::cout << "Дверь открыта. Лампа включена.\n";
	}

	void onDoorClose() {
		door = DOOR_CLOSED;
		std::cout << "Дверь закрыта.";
		lamp = (power == POWER_ON) ? LAMP_ON : LAMP_OFF;
		if (LAMP_ON)
			std::cout << "Лампа включена.\n";
		else
			std::cout << "Лампа выключена.\n";
	}

	void onCookingFinished() {
		power = POWER_OFF;
		lamp = LAMP_OFF;
		timeLeft = 0;
		std::cout << "\nГОТОВО! Питание и лампа выключены.\n\n";
	}

	void printStatus() const {
		std::cout << "\n"
			<< "  +-------------------------------+\n"
			<< "  |     Состояние системы         |\n"
			<< "  +-------------------------------+\n"
			<< "  |  Лампа  :  "
			<< (lamp == LAMP_ON ? "ВКЛ " : "ВЫКЛ") << "               |\n"
			<< "  |  Питание:  "
			<< (power == POWER_ON ? "ВКЛ " : "ВЫКЛ") << "               |\n"
			<< "  |  Дверь  :  "
			<< (door == DOOR_OPEN ? "ОТКР" : "ЗАКР") << "               |\n"
			<< "  |  Время  :  " << timeLeft << " сек              "
			<< "|\n"
			<< "  +-------------------------------+\n\n";
	}

public:
	ElectronicOven() : lamp(LAMP_OFF), door(DOOR_CLOSED), power(POWER_OFF), timeLeft(0) {
		std::cout << "Печь инициализирована. \nНачальное состояние: дверь закрыта, лампа выключена.\n\n";
	}

	void pressButton() {
		if (door == DOOR_OPEN)
			std::cout << "Нет эффекта — дверь открыта.\n";
		else if (power == POWER_ON) {
			timeLeft += 60;
			std::cout << "+1 минута. Осталось: " << timeLeft << " сек.\n";
		}
		else {
			power = POWER_ON;
			lamp = LAMP_ON;
			timeLeft = 60;
			std::cout << "Начало приготовления. Время: 60 сек.\n";
		}
	}

	void toggleDoor() {
		if (door == DOOR_CLOSED)
			onDoorOpen();
		else
			onDoorClose();
	}

	void tick() {
		if (power == POWER_OFF)
			std::cout << "Печь не работает.\n";
		if (power == POWER_ON)
			--timeLeft;
		if (timeLeft <= 0 && power == POWER_ON)
			onCookingFinished();
		else if (power == POWER_ON)
			std::cout << "Осталось: " << timeLeft << " сек.\n";
	}

	void run() {
		std::cout << "Команды:\n"
			<< "b — нажать кнопку\n"
			<< "d — переключить дверь\n"
			<< "t — тик таймера (1 сек)\n"
			<< "s — показать состояние\n"
			<< "q — выход\n\n";

		char cmd = '-';
		while (cmd != 'q') {
			std::cin >> cmd;

			switch (cmd) {
			case 'b': case 'B': pressButton(); break;
			case 'd': case 'D': toggleDoor(); break;
			case 't': case 'T': tick(); break;
			case 's': case 'S': printStatus(); break;
			case 'q': case 'Q': std::cout << "Выход\n"; cmd = 'q'; break;
			default: std::cout << "Неизвестная команда.\n";
			}
		}
	}
};

int main() {
	system("chcp 1251 && cls");
	std::cout << "=== Электронной печи ===\n\n";

	ElectronicOven oven;
	oven.run();

	return 0;
}
