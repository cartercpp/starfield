#include <iostream>
#include <algorithm>
#include <vector>
#include <random>
#include <chrono>
#include <thread>
#include <stop_token>
#define NOMINMAX
#include <Windows.h>

struct Star
{
	double m_x, m_y, m_z;
};

int main()
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO info;
	GetConsoleCursorInfo(h, &info);
	info.bVisible = false;
	SetConsoleCursorInfo(h, &info);

	auto moveCursor = [&h](int row, int column) {
		COORD pos{ .X = static_cast<SHORT>(column), .Y = static_cast<SHORT>(row) };
		SetConsoleCursorPosition(h, pos);
	};

	constexpr int rows = 300,
				  columns = 300,
				  scale = 40; // change if necessary

	std::random_device rd;
	std::uniform_real_distribution<double> xDist(0, columns - 1),
										   yDist(0, rows - 1),
										   zDist(scale * 2, scale * 5),
										   zDecrementDist(1, 3);

	std::vector<Star> stars(150);
	for (Star& starRef : stars)
	{
		starRef.m_x = xDist(rd);
		starRef.m_y = yDist(rd);
		starRef.m_z = zDist(rd);
	}

	std::jthread render{ [&](std::stop_token st) {
		std::vector<std::string> grid(rows, std::string(columns, ' '));

		while (!st.stop_requested())
		{
			for (Star& starRef : stars)
			{
				auto& [x, y, z] = starRef;

				const int row = static_cast<int>((y - rows / 2) / z * scale + rows / 2),
						  column = static_cast<int>((x - columns / 2) / z * scale + columns / 2);

				if ((row >= 0) && (row < rows) && (column >= 0) && (column < columns))
					grid[row][column] = 'o';

				z -= zDecrementDist(rd);

				if (z <= 0)
				{
					x = xDist(rd);
					y = yDist(rd);
					z = zDist(rd);
				}
			}

			moveCursor(0, 0);
			SetConsoleTextAttribute(
				h,
				FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY
			);

			for (int row = 0; row < rows; ++row)
			{
				std::cout << grid[row];
				if (row + 1 < rows)
					std::cout << '\n';

				grid[row] = std::string(columns, ' ');
			}
			std::cout << std::flush;

			std::this_thread::sleep_for(std::chrono::milliseconds(20));
		}
	} };
	std::cin.get();
}