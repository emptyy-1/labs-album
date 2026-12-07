#include <iostream>
#include <fstream>
#include <clocale>
#include <string>    //Для std::string и std::getline
#include <sstream>   //Для std::stringstream
#include <cstdio>    //Для EOF при проверке файла на пустоту
#include <iomanip>   //Для std::fixed и std::setprecision
#include <windows.h>

// Функция 1: настройка атрибутов консольного вывода
void setColor(int color) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, color);
}

// Функция 2: открытие файла и проверка, что он существует и не пуст
bool openFile(std::string fileName, std::ifstream& file) {
	// Открываем файл, который лежит рядом с программой
	file.open(fileName);

	//Проверка, открылся ли файл
	if (!file.is_open()) {
		setColor(12);
		std::cout << "Ошибка: не удалось открыть файл!" << std::endl;
		setColor(7);
		return false;
	}

	//Проверка, не пустой ли файл
	if (file.peek() == EOF) {
		setColor(12);
		std::cout << "Ошибка: файл пустой!" << std::endl;
		setColor(7);
		file.close();
		return false;
	}

	setColor(11);
	std::cout << "Успех! Файл открыт." << std::endl;
	setColor(7);
	return true;
}

// Функция 3: подготовка строки к разбору (меняем запятые на пробелы)
void replaceCommas(std::string& line) {
	//Пробегаем по символам и меняем запятые на пробелы (для успешного считывания)
	for (int i = 0; i < (int)line.length(); i++) {
		if (line[i] == ',' || line[i] == '\r') {
			line[i] = ' ';
		}
	}
}

// Функция 4: расчёт точности стрельбы в процентах (свой статистический показатель)
double calcAccuracy(int hits, int moves) {
	if (moves == 0) {
		return 0.0;
	}
	return (double)hits / moves * 100.0;
}

// Функция 5: перевод координаты вида "B7" или "J10" в индексы массива от 0 до 9
bool parseCoord(std::string coord, int& row, int& col) {
	if (coord.length() < 2 || coord.length() > 3) {
		return false;
	}

	// Буква столбца: A..J -> 0..9
	char letter = coord[0];
	if (letter >= 'a' && letter <= 'j') {
		letter = letter - 'a' + 'A'; // если буква маленькая, переводим в заглавную
	}
	if (letter < 'A' || letter > 'J') {
		return false;
	}
	col = letter - 'A';

	// Номер строки: "1".."10" -> 0..9
	if (coord.length() == 2) {
		if (coord[1] < '1' || coord[1] > '9') {
			return false;
		}
		row = (coord[1] - '0') - 1;
	}
	else {
		// Единственный допустимый вариант длиной 3 символа — строка "10"
		if (coord[1] != '1' || coord[2] != '0') {
			return false;
		}
		row = 9;
	}

	return true;
}

// Функция 6: очистка массивов открытых клеток перед началом новой партии
void clearFields(bool field1[10][10], bool field2[10][10], int& opened1, int& opened2) {
	for (int r = 0; r < 10; r++) {
		for (int c = 0; c < 10; c++) {
			field1[r][c] = false;
			field2[r][c] = false;
		}
	}
	opened1 = 0;
	opened2 = 0;
}

// Функция 7: вывод итоговой статистики на экран
void printStats(int wins1, int losses1, int wins2, int losses2,
	int moves1, int moves2, int turnChanges,
	int hits1, int hits2, int unopened1, int unopened2,
	double acc1, double acc2, double accTotal) {

	std::cout << std::fixed << std::setprecision(2);

	setColor(3);
	std::cout << "\n========================================" << std::endl;
	setColor(15);
	std::cout << "            Статистика игры" << std::endl;
	setColor(3);
	std::cout << "========================================" << std::endl;

	setColor(15);
	std::cout << "1. Победы и поражения:" << std::endl;
	setColor(7);
	std::cout << "   Игрок 1\tПобед: ";
	setColor(11); std::cout << wins1; setColor(7);
	std::cout << ", Поражений: " << losses1 << std::endl;

	std::cout << "   Игрок 2\tПобед: ";
	setColor(11); std::cout << wins2; setColor(7);
	std::cout << ", Поражений: " << losses2 << std::endl;

	setColor(15);
	std::cout << "2. Количество ходов:" << std::endl;
	setColor(7);
	std::cout << "   Игрок 1: ";
	setColor(11); std::cout << moves1; setColor(7);
	std::cout << ", Игрок 2: ";
	setColor(11); std::cout << moves2 << std::endl;

	setColor(15);
	std::cout << "3. Количество переходов хода: ";
	setColor(11); std::cout << turnChanges << std::endl;

	setColor(15);
	std::cout << "4. Количество успешных выстрелов:" << std::endl;
	setColor(7);
	std::cout << "   Игрок 1: ";
	setColor(11); std::cout << hits1; setColor(7);
	std::cout << ", Игрок 2: ";
	setColor(11); std::cout << hits2; setColor(7);
	std::cout << ", Всего: ";
	setColor(11); std::cout << (hits1 + hits2) << std::endl;

	setColor(15);
	std::cout << "5. Не открытых полей (по последней партии):" << std::endl;
	setColor(7);
	std::cout << "   Для игрока 1: ";
	setColor(11); std::cout << unopened1; setColor(7);
	std::cout << ", Для игрока 2: ";
	setColor(11); std::cout << unopened2; setColor(7);
	std::cout << ", Всего: ";
	setColor(11); std::cout << (unopened1 + unopened2) << std::endl;

	setColor(15);
	std::cout << "6. Точность стрельбы (доп. показатель):" << std::endl;
	setColor(7);
	std::cout << "   Игрок 1: ";
	setColor(11); std::cout << acc1 << "%"; setColor(7);
	std::cout << ", Игрок 2: ";
	setColor(11); std::cout << acc2 << "%"; setColor(7);
	std::cout << ", Общая: ";
	setColor(11); std::cout << accTotal << "%" << std::endl;

	setColor(3);
	std::cout << "========================================" << std::endl;
	setColor(7);
}

// Функция 8: запись итоговой статистики в текстовый файл
bool saveStatsToFile(std::string fileName,
	int wins1, int losses1, int wins2, int losses2,
	int moves1, int moves2, int turnChanges,
	int hits1, int hits2, int unopened1, int unopened2,
	double acc1, double acc2, double accTotal) {

	std::ofstream outFile(fileName);
	if (!outFile.is_open()) {
		setColor(12);
		std::cout << "Ошибка: не удалось создать файл отчёта!" << std::endl;
		setColor(7);
		return false;
	}

	outFile << std::fixed << std::setprecision(2);
	outFile << "=== Статистика игры ===" << std::endl;
	outFile << "1. Победы и поражения:" << std::endl;
	outFile << "   Игрок 1\tПобед: " << wins1 << ", Поражений: " << losses1 << std::endl;
	outFile << "   Игрок 2\tПобед: " << wins2 << ", Поражений: " << losses2 << std::endl;
	outFile << "2. Количество ходов:" << std::endl;
	outFile << "   Игрок 1: " << moves1 << ", Игрок 2: " << moves2 << std::endl;
	outFile << "3. Количество переходов хода: " << turnChanges << std::endl;
	outFile << "4. Количество успешных выстрелов:" << std::endl;
	outFile << "   Игрок 1: " << hits1 << ", Игрок 2: " << hits2
		<< ", Всего: " << (hits1 + hits2) << std::endl;
	outFile << "5. Не открытых полей (по последней партии):" << std::endl;
	outFile << "   Для игрока 1: " << unopened1 << ", Для игрока 2: " << unopened2
		<< ", Всего: " << (unopened1 + unopened2) << std::endl;
	outFile << "6. Точность стрельбы (доп. показатель):" << std::endl;
	outFile << "   Игрок 1: " << acc1 << "%, Игрок 2: " << acc2
		<< "%, Общая: " << accTotal << "%" << std::endl;

	outFile.close();
	return true;
}

int main() {
	//Поддержка русского языка
	SetConsoleOutputCP(65001);
	setlocale(LC_ALL, ".UTF-8");

	std::ifstream file;
	if (!openFile("protocol.txt", file)) {
		std::cout << "\nНажмите Enter для выхода...";
		std::cin.get();
		return 1;
	}

	//Счётчики для статистики (для каждого игрока)
	int wins1 = 0, losses1 = 0;
	int wins2 = 0, losses2 = 0;
	int moves1 = 0, moves2 = 0;
	int turnChanges = 0;
	int hits1 = 0, hits2 = 0;

	//Поля открытых клеток (10x10) для каждого игрока в текущей партии
	bool field1[10][10] = {}; // клетки, по которым уже стрелял Игрок 1
	bool field2[10][10] = {}; // клетки, по которым уже стрелял Игрок 2
	int opened1 = 0, opened2 = 0;
	bool needReset = false;      // флаг очистки полей перед началом новой партии
	bool gameInProgress = false; // флаг незавершённой партии

	//Читаем файл
	std::string line;
	while (std::getline(file, line)) {
		setColor(8);
		std::cout << "Строка из файла: " << line << std::endl;
		setColor(7);

		replaceCommas(line);

		//Загружаем очищенную строку в строковый поток ss
		std::stringstream ss(line);

		//Переменные для хранения параметров
		int recordNum = 0;
		int player = 0;
		std::string command;
		std::string coord;

		// Если строка пустая или в ней нет номера, игрока и команды — пропускаем её
		if (!(ss >> recordNum >> player >> command)) {
			continue;
		}

		//Обработка команд

		//Если выстрел - считаем ходы игроков и отмечаем открытую клетку
		if (command == "SHOT") {
			// Если предыдущая партия завершилась (EXIT), очищаем поля для новой
			if (needReset) {
				clearFields(field1, field2, opened1, opened2);
				needReset = false;
			}
			gameInProgress = true;

			ss >> coord;
			int row = 0, col = 0;
			bool validCoord = parseCoord(coord, row, col);

			setColor(3);
			if (player == 1) {
				moves1++;
				if (validCoord && !field1[row][col]) {
					field1[row][col] = true;
					opened1++;
				}
				std::cout << " -> Ход игрока 1 (" << coord << "), всего ходов: " << moves1
					<< ", открыто полей: " << opened1 << std::endl;
			}
			else if (player == 2) {
				moves2++;
				if (validCoord && !field2[row][col]) {
					field2[row][col] = true;
					opened2++;
				}
				std::cout << " -> Ход игрока 2 (" << coord << "), всего ходов: " << moves2
					<< ", открыто полей: " << opened2 << std::endl;
			}
			setColor(7);
		}
		//Если промах - фиксируем переход хода
		else if (command == "MISS") {
			turnChanges++;
			setColor(7);
			std::cout << " -> Промах, переходов хода: " << turnChanges << std::endl;
		}
		//Если попадание или потопление - засчитываем успешный выстрел стрелявшему (противнику)
		else if (command == "HIT" || command == "SUNK") {
			setColor(11);
			if (player == 1) {
				// Игрок 1 сообщил о попадании по себе -> попал Игрок 2
				hits2++;
				std::cout << " -> Попадание игрока 2, всего попаданий: " << hits2 << std::endl;
			}
			else if (player == 2) {
				// Игрок 2 сообщил о попадании по себе -> попал Игрок 1
				hits1++;
				std::cout << " -> Попадание игрока 1, всего попаданий: " << hits1 << std::endl;
			}
			setColor(7);
		}
		//Если конец игры - считаем победы и поражения
		else if (command == "EXIT") {
			setColor(15);
			//Игрок, который написал EXIT - проиграл, значит победа засчитывается противнику
			if (player == 1) {
				losses1++;
				wins2++;
				std::cout << " -> Партия завершена. Победил игрок 2." << std::endl;
			}
			else if (player == 2) {
				losses2++;
				wins1++;
				std::cout << " -> Партия завершена. Победил игрок 1." << std::endl;
			}
			setColor(7);
			needReset = true;
			gameInProgress = false;
		}
	}

	//Закрываем файл
	file.close();

	if (gameInProgress) {
		setColor(12);
		std::cout << "\nВнимание: последняя партия в протоколе не завершена (отсутствует EXIT)." << std::endl;
		setColor(7);
	}

	//Вычисляем оставшиеся не открытые поля и точность стрельбы
	int unopened1 = 100 - opened1;
	int unopened2 = 100 - opened2;
	double acc1 = calcAccuracy(hits1, moves1);
	double acc2 = calcAccuracy(hits2, moves2);
	double accTotal = calcAccuracy(hits1 + hits2, moves1 + moves2);

	//Вывод итоговых результатов на экран
	printStats(wins1, losses1, wins2, losses2,
		moves1, moves2, turnChanges,
		hits1, hits2, unopened1, unopened2,
		acc1, acc2, accTotal);

	//Запись конечных показателей в текстовый файл
	if (saveStatsToFile("report.txt",
		wins1, losses1, wins2, losses2,
		moves1, moves2, turnChanges,
		hits1, hits2, unopened1, unopened2,
		acc1, acc2, accTotal)) {
		setColor(11);
		std::cout << "\nОтчёт успешно сохранён в файл report.txt" << std::endl;
		setColor(7);
	}

	setColor(8);
	std::cout << "\nНажмите Enter для выхода...";
	setColor(7);
	std::cin.get();

	return 0;
}
