#pragma once
#include <vector>
#include <algorithm>
#include <random>

namespace
{
	int tileSize = 24;
}

struct Size
{
	int w;
	int h;
};
struct Pos
{
	int x;
	int y;
};
struct MapTile
{
	int tile;
	int parent;
};

enum
{
	Wall=0,
	Way,
	Start,
	Goal,
	Root
};

class Maze
{
public:
	Maze();
	Maze(int w, int h);
	~Maze();

	Size GetSize() { return size; }
	int GetTile(int x, int y) { return map[y * size.w + x].tile; }

private:
	bool IsDeadEnd(int n);
	Size size = { 25,25 };
	Pos start = { 1,1 };
	std::vector<MapTile> map;
	std::vector<Pos> deadEnds;
	void Create(int x, int y, int parent);
	bool BFS(int sx, int sy, int gx, int gy);
};

