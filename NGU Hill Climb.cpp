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
const int w = 20;
const int h = 17;
const int iterations = 500;

enum tileType {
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

vector<tile> getAdjacent (tile center) {
	vector<tile> result;
	int x = center.x, y = center.y;
	if(x > 0) {
		if(y > 0) {
			result.push_back({x-1, y-1});
		}
		if(y < h-1) {
			result.push_back({x-1, y+1});
		}
		result.push_back({x-1, y});
	}
	if (x < w-1) {
		if(y > 0) {
			result.push_back({x+1, y-1});
		}
		if(y < h-1) {
			result.push_back({x+1, y+1});
		}
		result.push_back({x+1, y});
	}
	if(y > 0) {
		result.push_back({x, y-1});
	}
	if(y < h-1) {
		result.push_back({x, y+1});
	}
	return result;
}

vector<tile> getKnightable (tile center) {
	vector<tile> result;
	int x = center.x, y = center.y;
	if(x > 0 && y > 1) {
		result.push_back({x-1, y-2});
	}
	if(x > 1 && y > 0) {
		result.push_back({x-2, y-1});
	}
	if(x < w-1 && y > 1) {
		result.push_back({x+1, y-2});
	}
	if(x < w-2 && y > 0) {
		result.push_back({x+2, y-1});
	}
	if(x > 0 && y < h-2) {
		result.push_back({x-1, y+2});
	}
	if(x > 1 && y < h-1) {
		result.push_back({x-2, y+1});
	}
	if(x < w-1 && y < h-2) {
		result.push_back({x+1, y+2});
	}
	if(x < w-2 && y < h-1) {
		result.push_back({x+2, y+1});
	}
	return result;
}

double getNormalValue(tile target, const vector<vector<tileType> > config) {
	double result = 1;
	vector<tile> Bc = getAdjacent(target);
	for(int i = 0; i < Bc.size(); i++) {
		if(config[Bc[i].y][Bc[i].x] == beacon) {
			result += beaconValue;
		}
	}
	vector<tile> Kn = getKnightable(target);
	for(int i = 0; i < Kn.size(); i++) {
		if(config[Kn[i].y][Kn[i].x] == knight) {
			result += knightValue;
		}
	}
	return result;
}

double getBeaconValue(tile target, const vector<vector<tileType> > config) {
	double result = 0;
	vector<tile> Bc = getAdjacent(target);
	for(int i = 0; i < Bc.size(); i++) {
		if(config[Bc[i].y][Bc[i].x] == normal) {
			result += beaconValue;
		}
	}
	return result;
}

double getKnightValue(tile target, const vector<vector<tileType> > config) {
	double result = 0;
	vector<tile> Kn = getKnightable(target);
	for(int i = 0; i < Kn.size(); i++) {
		if(config[Kn[i].y][Kn[i].x] == normal) {
			result += knightValue;
		}
	}
	return result;
}

int main(int argc, char *argv[]) {
	
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> i_dis(0, 2);
	std::uniform_real_distribution<double> d_dis(0.0, 1.0);
	
	/*string layout;
	out << "width: ";
	cin >> w;
	cout << "height: ";
	cin >> h;*/
	/*cout << "layout: ";
	cin >> layout;*/
	
	vector<vector<tileType> > tiles;
	vector<tile> order;
	
	/*for(int i = 0; i < layout.size(); i++) {
		if(layout[i] == '.' || layout[i] == 'x') {
			tiles.push_back(blocked);
		} else if(layout[i] == '0') {
			tiles.push_back(normal);
		}
	}*/
	int count = 0;
	for(int y = 0; y < h; y++) {
		vector<tileType> row;
		for(int x = 0; x < w; x++) {
			char ch;
			cin >> ch;
			while(ch == '\n') {
				cin >> ch;
			}
			if(ch == '.' || ch == 'x') {
				row.push_back(blocked);
			} else if(ch == '0' || ch == 'o') {
				row.push_back(normal);
				count++;
			} else {
				exit(1);
			}
			order.push_back({x,y});
		}
		tiles.push_back(row);
	}
	
	cout << count << " unblocked tiles exist." << endl;
	
	double bestScore = 0;
	string bestConfig = "";
	
	for(int it = 0; it < iterations; it++) {	
		vector<vector<tileType> > config = tiles;
		// random starting configuration
		for(int x = 0; x < w; x++) {
			for(int y = 0; y < h; y++) {
				if(config[y][x] == blocked) {
					continue;
				}
				int rng = i_dis(gen);
				if(rng == 0) {
					config[y][x] = normal;
				} else if(rng == 1) {
					config[y][x] = beacon;
				} else {
					config[y][x] = knight;
				}
			}
		}
		// local optimisation loop
		bool done = false;
		while(!done) {
			done = true;
			shuffle(order.begin(), order.end(), gen);
			for(int i = 0; i < order.size(); i++) {
				if(config[order[i].y][order[i].x] == blocked) {
					continue;
				}
				double normalScore = getNormalValue(order[i], config);
				double beaconScore = getBeaconValue(order[i], config);
				double knightScore = getKnightValue(order[i], config);
				
				if(normalScore >= beaconScore && normalScore >= knightScore) {
					if(config[order[i].y][order[i].x] != normal) {
						done = false;
					}
					config[order[i].y][order[i].x] = normal;
				} else if(beaconScore >= knightScore) {
					if(config[order[i].y][order[i].x] != beacon) {
						done = false;
					}
					config[order[i].y][order[i].x] = beacon;
				} else {
					if(config[order[i].y][order[i].x] != knight) {
						done = false;
					}
					config[order[i].y][order[i].x] = knight;
				}
			}
		}
		// present results
		double finalScore = 0;
		for(int x = 0; x < w; x++) {
			for(int y = 0; y < h; y++) {
				if(config[y][x] == normal) {
					finalScore += getNormalValue({x,y}, config);
				}
			}
		}
		if(finalScore > bestScore) {
			bestScore = finalScore;
			bestConfig = "";
			cout << endl << "[" << it+1 << "] New best score: " << bestScore << endl;
			for(int y = 0; y < h; y++) {
				for(int x = 0; x < w; x++) {
					if(config[y][x] == blocked) {
						cout << ".";
						bestConfig += '.';
					} else if(config[y][x] == normal) {
						cout << "o";
						bestConfig += 'o';
					} else if(config[y][x] == beacon) {
						cout << "*";
						bestConfig += '*';
					} else if(config[y][x] == knight) {
						cout << "N";
						bestConfig += 'N';
					}
				}
				cout << endl;
				bestConfig += '\n';
			}
			cout << endl;
		} else {
			cout << "[" << it+1 << "] Score of " << 
					finalScore << " is not an improvement." << endl;
		}
	}
	cout << "Final score: " << bestScore << endl << bestConfig << endl;
}