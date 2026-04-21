#include <iostream>
#include <string>

enum LampState  { LAMP_OFF,    LAMP_ON    };
enum DoorState  { DOOR_CLOSED, DOOR_OPEN  };
enum PowerState { POWER_OFF,   POWER_ON   };

class ElectronicOven {

private:
    LampState  lamp;      
    DoorState  door;   
    PowerState power;
    int        timeLeft; 

    void onDoorOpen() {
        door = DOOR_OPEN;
        lamp = LAMP_ON;
        if (power == POWER_ON) {
            power    = POWER_OFF;
            timeLeft = 0;
            std::cout << "  [!] Процесс прерван — дверь открыта. Время сброшено.\n";
        }
        std::cout << "  [ДВЕРЬ]   Открыта. Лампа включена.\n";
    }

    void onDoorClose() {
        door = DOOR_CLOSED;
        lamp = LAMP_OFF;
        std::cout << "  [ДВЕРЬ]   Закрыта. Лампа выключена.\n";
    }

    void onCookingFinished() {
        power    = POWER_OFF;
        lamp     = LAMP_OFF;
        timeLeft = 0;
        std::cout << "\n  *** ГОТОВО! Питание и лампа выключены. ***\n\n";
    }

   void printStatus() const {
        std::cout << "\n"
                  << "  +-------------------------------+\n"
                  << "  |     Состояние системы         |\n"
                  << "  +-------------------------------+\n"
                  << "  |  Лампа  :  "
                  << (lamp  == LAMP_ON   ? "ВКЛ " : "ВЫКЛ") << "               |\n"
                  << "  |  Питание:  "
                  << (power == POWER_ON  ? "ВКЛ " : "ВЫКЛ") << "               |\n"
                  << "  |  Дверь  :  "
                  << (door  == DOOR_OPEN ? "ОТКР" : "ЗАКР") << "               |\n"
                  << "  |  Время  :  " << timeLeft << " сек"
                  << (timeLeft < 10 ? "              " : (timeLeft < 100 ? "             " : "            "))
                  << "|\n"
                  << "  +-------------------------------+\n\n";
    }

public:

    // Начальное состояние по условию задачи: дверь закрыта, лампа погашена, питание выключено
    ElectronicOven() : lamp(LAMP_OFF), door(DOOR_CLOSED), power(POWER_OFF), timeLeft(0)
    {
        std::cout << "  [INIT] Печь инициализирована.\n"
                  << "         Начальное состояние: дверь закрыта, лампа выключена.\n\n";
    }

    void pressButton() {
        if (door == DOOR_OPEN) {
            std::cout << "  [КНОПКА]  Нет эффекта — дверь открыта.\n";
            return;
        }
        if (power == POWER_ON) {
            timeLeft += 60;
            std::cout << "  [КНОПКА]  +1 минута. Осталось: " << timeLeft << " сек.\n";
        } else {
            power    = POWER_ON;
            lamp     = LAMP_ON;
            timeLeft = 60;
            std::cout << "  [КНОПКА]  Начало приготовления. Время: 60 сек.\n";
        }
    }

    void toggleDoor() {
        if (door == DOOR_CLOSED)
            onDoorOpen();
        else
            onDoorClose();
    }

    void tick() {
        if (power != POWER_ON) {
            std::cout << "  [ТАЙМЕР]  Печь не работает.\n";
            return;
        }
        --timeLeft;
        if (timeLeft <= 0) {
            onCookingFinished();
        } else {
            std::cout << "  [ТАЙМЕР]  Осталось: " << timeLeft << " сек.\n";
        }
    }

    void run() {
        std::cout << "  Команды:\n"
                  << "    b — нажать кнопку\n"
                  << "    d — переключить дверь\n"
                  << "    t — тик таймера (1 сек)\n"
                  << "    s — показать состояние\n"
                  << "    q — выход\n\n";

        char cmd;
        while (true) {
            std::cout << "> ";
            std::cin >> cmd;

            switch (cmd) {
                case 'b': case 'B': pressButton();  break;
                case 'd': case 'D': toggleDoor();   break;
                case 't': case 'T': tick();          break;
                case 's': case 'S': printStatus();   break;
                case 'q': case 'Q':
                    std::cout << "  [ВЫХОД] Симуляция завершена.\n";
                    return;
                default:
                    std::cout << "  [!] Неизвестная команда.\n";
            }
        }
    }
};

int main() {
    system("chcp 65001 < nul");
    std::cout << "=== Имитация работы электронной печи ===\n\n";

    ElectronicOven oven;  // создание объекта — вызов конструктора
    oven.run();            // запуск цикла управления

    return 0;
}
