#include "Maze.h"
#include <vector>
#include <queue>
#include "Input.h"

enum Dir
{
	Up=0,
	Right,
	Down,
	Left
};
namespace
{
	const int dx[4] = { -1,1,0,0 };
	const int dy[4] = { 0,0,1,-1 };
	std::mt19937 rng(std::random_device{}());
}

Maze::Maze()
{
	for (int i = 0;i < size.h * size.w;i++)
	{
		map.push_back({ Wall});
	}

	map[1 * size.w + 1].tile = Start;
	Create(start.x, start.y, start.y * size.w + start.x);

	for (int i = 0;i < map.size();i++)
	{
		if (IsDeadEnd(i))
		{
			deadEnds.push_back({ i % size.w,i / size.w });
		}
	}
	std::shuffle(deadEnds.begin(), deadEnds.end(), rng);
	Pos g = deadEnds[rand() % deadEnds.size()];
	map[g.y * size.w + g.x].tile = Goal;

	map[start.y * size.w + start.x].tile = Start;
}
Maze::Maze(int w, int h)
{
	size.w = w;
	size.h = h;
	for (int i = 0;i < size.h * size.w;i++)
	{
		map.push_back({ Wall });
	}
	map[1 * size.w + 1].tile = Start;
	Create(start.x, start.y, start.y * size.w + start.x);

	for (int i = 0;i < map.size();i++)
	{
		if (IsDeadEnd(i))
		{
			deadEnds.push_back({ i % size.w,i / size.w });
		}
	}
	std::shuffle(deadEnds.begin(), deadEnds.end(), rng);
	Pos goal = deadEnds[rand() % deadEnds.size()];
	map[goal.y * size.w + goal.x].tile = Goal;

	map[start.y * size.w + start.x].tile = Start;

	BFS(start.x, start.y, goal.x, goal.y);

	int x = goal.x;
	int y = goal.y;

	while (!(x == start.x && y == start.y))
	{
		if(map[y*size.w + x].tile != Goal)
			map[y*size.w + x].tile = 4;

		auto p = map[y * size.w + x].parent;

		x = p % size.w;
		y = p / size.w;
	}
}

Maze::~Maze()
{
}

void Maze::Create(int x, int y, int parent)
{
	map[y * size.w + x].tile = Way;
	map[y * size.w + x].parent = parent;

	std::vector<int> dir = { Dir::Up,Dir::Right,Dir::Down,Dir::Left };
	std::shuffle(dir.begin(), dir.end(), rng);

	for (int i = 0;i < dir.size();i++)
	{
		int d = dir[i];

		int nx = x + dx[d] * 2;
		int ny = y + dy[d] * 2;

		if (nx <= 0 || nx >= size.w - 1 || ny <= 0 || ny >= size.h - 1)
		{
			continue;
		}

		if (map[ny * size.w + nx].tile == Wall)
		{
			map[(y + dy[d]) * size.w + (x + dx[d])].tile = Way;
			map[(y + dy[d]) * size.w + (x + dx[d])].parent = y * size.w + x;
			Create(nx, ny, y * size.w + x);
		}
	}
}

bool Maze::BFS(int sx, int sy, int gx, int gy)
{
	std::vector<bool> visited;
	for (int i = 0;i < map.size();i++)
	{
		visited.push_back(false);
	}

	std::queue<int> q;
	q.push(sy * size.w + sx);
	visited[sy * size.w + sx] = true;

	while (!q.empty())
	{
		auto now = q.front();
		q.pop();

		int pos = now;

		if (pos % size.w == gx && pos / size.w == gy)
		{
			return true;
		}

		for (int i = 0;i < 4;i++)
		{
			int nx = pos % size.w + dx[i];
			int ny = pos / size.h + dy[i];

			if (map[pos].tile == Way) continue;
			if (visited[pos]) continue;

			visited[pos] = true;
			
			q.push(ny * size.w + nx);
		}
	}

	return false;
}


bool Maze::IsDeadEnd(int n)
{
	int x = n % size.w;
	int y = n / size.w;
	if (map[n].tile != Way)
	{
		return false;
	}

	int count = 0;

	for (int i = 0;i < 4;i++)
	{
		int nx = x + dx[i];
		int ny = y + dy[i];

		if (map[ny * size.w + nx].tile == Way)
			count++;
	}

	return count == 1;
}