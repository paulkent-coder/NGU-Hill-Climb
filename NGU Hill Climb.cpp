#include <iostream>
#include <vector>
#include <random>

using namespace std;

/*

Tutorial Island

........oo..........
........ooo....o....
.......o.oo...ooooo.
.......ooooo.oooooo.
........oo..ooooooo.
...oooo.oo...o.o.oo.
...oooooooo.oooooooo
...oooooooo.o..o....
...oooooooooo..o....
...oooooooooo..o....
......oo.oooooooooo.
.............ooo..o.
.......ooo...oooooo.
..o....ooo...oooooo.
..oo...ooo..........
....................
....................

Flesh World

........o.....oooooo
oooo.ooooo.....ooo..
ooooxoo..xo..oooooo.
o..ooxooooooooo.oo..
o....ooooooooooooo..
o....ooooooooooooooo
o..ooooooooooooooooo
oooooooooooooooo.xoo
oooooooo....ooooooo.
.oooooo......oooooo.
ooo.o.o......ooooo..
ooo.o.o......oooo...
ooo.o.o......oooooo.
ooo.o.oo....oooooo..
ooo.o.oooooooooo....
oooooooooooo.oo.....
.ooooooooooooo......

Planet Tronne

o.ooo..ooooooooooooo
..xoo.ooooo.ooo..oo.
oxoxoxo.oooooxx..xxx
ooo..ooooooo.xoxxoox
ooo..ooooooo.xxxxxxx
ooooooo.o.oo.xxxx.xx
ooo.oo...ooooooo.ooo
..oooooooo..oooooooo
ooooo..o.ooooooooooo
oooo.oo..oooooo..ooo
ooooooooo.o.ooo...oo
......ooo.ooooo....o
oo.oo..o...oo.....oo
oo.oo.ooo.ooooo.ooo.
.......oooo...oooo.o
oo.oo.xooo..o.ooo.oo
oo.ox...ooo.oooo.ooo

*/

const double beaconValue = 0.3;
const double knightValue = 0.3;
const int width = 20;
const int height = 17;
const int iterations = 500;

enum class tileType : std::uint8_t {
	blocked,
	normal,
	beacon,
	knight
};

struct result {
	vector<tileType> layout;
	double value; 
};

struct tile {
	int x;
	int y;
};

auto getAdjacent (tile center) -> vector<tile> {
	vector<tile> result;
	int x = center.x; // NOLINT
	int y = center.y; // NOLINT
	if(x > 0) {
		if(y > 0) {
			result.push_back({x-1, y-1});
		}
		if(y < height-1) {
			result.push_back({x-1, y+1});
		}
		result.push_back({x-1, y});
	}
	if (x < width-1) {
		if(y > 0) {
			result.push_back({x+1, y-1});
		}
		if(y < height-1) {
			result.push_back({x+1, y+1});
		}
		result.push_back({x+1, y});
	}
	if(y > 0) {
		result.push_back({x, y-1});
	}
	if(y < height-1) {
		result.push_back({x, y+1});
	}
	return result;
}

auto getKnightable (tile center) -> vector<tile> {
	vector<tile> result;
	int x = center.x; // NOLINT
	int y = center.y; // NOLINT
	if(x > 0 && y > 1) {
		result.push_back({x-1, y-2});
	}
	if(x > 1 && y > 0) {
		result.push_back({x-2, y-1});
	}
	if(x < width-1 && y > 1) {
		result.push_back({x+1, y-2});
	}
	if(x < width-2 && y > 0) {
		result.push_back({x+2, y-1});
	}
	if(x > 0 && y < height-2) {
		result.push_back({x-1, y+2});
	}
	if(x > 1 && y < height-1) {
		result.push_back({x-2, y+1});
	}
	if(x < width-1 && y < height-2) {
		result.push_back({x+1, y+2});
	}
	if(x < width-2 && y < height-1) {
		result.push_back({x+2, y+1});
	}
	return result;
}

auto getNormalValue(tile target, const vector<vector<tileType> >& config) -> double {
	double result = 1;
	vector<tile> beaconSpots = getAdjacent(target);
	for(tile spot : beaconSpots) {
		if(config[spot.y][spot.x] == tileType::beacon) {
			result += beaconValue;
		}
	}
	vector<tile> knightSpots = getKnightable(target);
	for(tile spot : knightSpots) {
		if(config[spot.y][spot.x] == tileType::knight) {
			result += knightValue;
		}
	}
	return result;
}

auto getBeaconValue(tile target, const vector<vector<tileType> >& config) -> double {
	double result = 0;
	vector<tile> beaconCoverage = getAdjacent(target);
	for(tile spot : beaconCoverage) {
		if(config[spot.y][spot.x] == tileType::normal) {
			result += beaconValue;
		}
	}
	return result;
}

auto getKnightValue(tile target, const vector<vector<tileType> >& config) -> double {
	double result = 0;
	vector<tile> knightCoverage = getKnightable(target);
	for(tile spot : knightCoverage) {
		if(config[spot.y][spot.x] == tileType::normal) {
			result += knightValue;
		}
	}
	return result;
}

auto main(int argc, char *argv[]) -> int {
	
	std::random_device random;
	std::mt19937 gen(random());
	std::uniform_int_distribution<int> i_dis(0, 2);
	std::uniform_real_distribution<double> d_dis(0.0, 1.0);
	
	vector<vector<tileType> > tiles;
	vector<tile> order;
	
	int count = 0;
	for(int y = 0; y < height; y++) { // NOLINT
		vector<tileType> row;
		for(int x = 0; x < width; x++) { // NOLINT
			char curr; // NOLINT
			cin >> curr;
			while(curr == '\n') {
				cin >> curr;
			}
			if(curr == '.' || curr == 'x') {
				row.push_back(tileType::blocked);
			} else if(curr == '0' || curr == 'o') {
				row.push_back(tileType::normal);
				count++;
			} else {
				exit(1);
			}
			order.push_back({x,y});
		}
		tiles.push_back(row);
	}
	
	cout << count << " unblocked tiles exist.\n";
	
	double bestScore = 0;
	string bestConfig;
	
	for(int it = 0; it < iterations; it++) {	
		vector<vector<tileType> > config = tiles;
		// random starting configuration
		for(int x = 0; x < width; x++) { // NOLINT
			for(int y = 0; y < height; y++) { // NOLINT
				if(config[y][x] == tileType::blocked) {
					continue;
				}
				int rng = i_dis(gen);
				if(rng == 0) {
					config[y][x] = tileType::normal;
				} else if(rng == 1) {
					config[y][x] = tileType::beacon;
				} else {
					config[y][x] = tileType::knight;
				}
			}
		}
		// local optimisation loop
		bool done = false;
		while(!done) {
			done = true;
			shuffle(order.begin(), order.end(), gen);
			for(tile spot : order) {
				if(config[spot.y][spot.x] == tileType::blocked) {
					continue;
				}
				double normalScore = getNormalValue(spot, config);
				double beaconScore = getBeaconValue(spot, config);
				double knightScore = getKnightValue(spot, config);
				
				if(normalScore >= beaconScore && normalScore >= knightScore) {
					if(config[spot.y][spot.x] != tileType::normal) {
						done = false;
					}
					config[spot.y][spot.x] = tileType::normal;
				} else if(beaconScore >= knightScore) {
					if(config[spot.y][spot.x] != tileType::beacon) {
						done = false;
					}
					config[spot.y][spot.x] = tileType::beacon;
				} else {
					if(config[spot.y][spot.x] != tileType::knight) {
						done = false;
					}
					config[spot.y][spot.x] = tileType::knight;
				}
			}
		}
		// present results
		double finalScore = 0;
		for(int x = 0; x < width; x++) { // NOLINT
			for(int y = 0; y < height; y++) { // NOLINT
				if(config[y][x] == tileType::normal) {
					finalScore += getNormalValue({x,y}, config);
				}
			}
		}
		if(finalScore > bestScore) {
			bestScore = finalScore;
			bestConfig = "";
			cout << "\n[" << it+1 << "] New best score: " << bestScore << "\n";
			for(int y = 0; y < height; y++) { // NOLINT
				for(int x = 0; x < width; x++) { // NOLINT
					if(config[y][x] == tileType::blocked) {
						cout << ".";
						bestConfig += '.';
					} else if(config[y][x] == tileType::normal) {
						cout << "o";
						bestConfig += 'o';
					} else if(config[y][x] == tileType::beacon) {
						cout << "*";
						bestConfig += '*';
					} else if(config[y][x] == tileType::knight) {
						cout << "N";
						bestConfig += 'N';
					}
				}
				cout << "\n";
				bestConfig += '\n';
			}
			cout << "\n";
		} else {
			cout << "[" << it+1 << "] Score of " << 
					finalScore << " is not an improvement.\n";
		}
	}
	cout << "Final score: " << bestScore << "\n" << bestConfig << "\n";
}