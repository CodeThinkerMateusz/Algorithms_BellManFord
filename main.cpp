#include <iostream>
#include <vector>


using namespace std;

struct triple {
	int start, end, value;
};


void take_edges() {
	int n;
	int m;
	cin >> n >> m;

	vector<triple> edge(m);

	for (int i = 0; i < m; i++) {
		cin >> edge[i].start >> edge[i].end >> edge[i].value;
	}

	int* dist = new int[n];
	for (int i = 0; i < n; i++) {
		dist[i] = INT_MAX;
	}
	dist[0] = 0;

	int* parent = new int[n];
	for (int i = 0; i < n; i++) parent[i] = -1;
	// zeby zapamietywac sciezke 

	for (int i = 1; i <= n - 1; i++) {
		for (int j = 0; j < m; j++) {
			int start = edge[j].start;
			int end = edge[j].end;
			int value = edge[j].value;


			if (dist[start] != INT_MAX) {
				if (dist[start] + value < dist[end]) {
					dist[end] = dist[start] + value;
					parent[end] = start;
					// uzupelniamy poprzednika  end 
				}
			}
		}
	}

	if (dist[n - 1] == INT_MAX) {
		cout << "I" << endl;
		return;
	}

	for (int j = 0; j < m; j++) {
		int start = edge[j].start;
		int end = edge[j].end;
		int value = edge[j].value;

		if (dist[start] + value < dist[end]) {
			cout << "NC" << endl;
			return;
		}
	}

	cout << dist[n - 1] << endl;
	vector<int> path;
	int i = n - 1;

	while (i != -1) {
		path.push_back(i);

		//cout << i << ' ';
		i = parent[i];
	}

	// this  is  reverse  order  we  have to swap

	for (int i = (int)path.size() - 1; i >= 0; i--) {
		cout << path[i] << ' ';
	}
	cout << endl;

}


int main() {
	int z;
	cin >> z;
	while (z--) {
		take_edges();
	}
}