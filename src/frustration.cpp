#include <cstdio>
#include <bitset>
#include <iostream>
#include <string>
#include <cassert>
#include <cstring>
using namespace std;

/*
 * Author: Nino Bašić <nino.basic@upr.si>
 *
 * This program computes the bipartite edge frustration of graphs given in graph6 format (see https://users.cecs.anu.edu.au/~bdm/data/formats.txt
 * for details on the graph6 format). The bipartite edge frustration of a graph is the minimum number of edges whose removal makes the graph
 * bipartite; equivalently, it measures how far the graph is from being bipartite by eliminating all odd cycles with a minimum-size edge set.
 *
 * The program operates on files. It reads a sequence of graphs encoded in graph6 format from an input file and writes, to an output file, 
 * one integer per graph giving its bipartite edge frustration value. Graphs are processed sequentially (so the entire input is not stored in
 * memory at once.)
 *
 * Computing bipartite edge frustration is an NP-hard optimization problem. Consequently, the algorithm used by the program has exponential-time
 * complexity in the worst case, with running time growing rapidly as the number of vertices increases. The program is therefore intended for small
 * graphs.
 *
 * Usage: ./frustration input.g6 output.fru
 *
 * Here input.g6 contains graphs in graph6 format, and output.fru will contain the bipartite edge frustration values, one per input graph.
 */

#define N_MAX 25
#define M_MAX 300

int n, m;
int edges[M_MAX][2];
int neigh[N_MAX];
int allVertices;
int bestPhi;
int bestMask;

void search(int v, int wMask, int whiteWhite, int blackBlack) {
	if (v == n) return;
	search(v + 1, wMask, whiteWhite, blackBlack);  // Vertex v remains white
	int loss = __builtin_popcount(neigh[v] & wMask);
	int gain = __builtin_popcount(neigh[v] & (wMask^allVertices));
	int phi = whiteWhite + blackBlack - loss + gain;
	int newMask = wMask^(1<<v);
	if (phi < bestPhi) { bestPhi = phi; bestMask = newMask; }
	search(v + 1, newMask, whiteWhite - loss, blackBlack + gain);  // Vertex v becomes black
}

void load_graph6(string g6s) {
	string x = "";
	n = g6s[0] - 63;
	m = 0;
	int maxEdges = n * (n - 1) / 2;
	int numChars = maxEdges / 6;
	if (maxEdges % 6 > 0) numChars++;
	assert(g6s.length() == numChars + 1);
	for (int i=1; i<g6s.length(); i++) {
		string chunk = "";
		int package = g6s[i] - 63;
		for (int j=0; j<6; j++) {
			chunk = (char)('0' + package % 2) + chunk;
			package /= 2;
		}
		x += chunk;
	}
	int count = 0;
	for (int i=0; i<n; i++) neigh[i] = 0;
	for (int a=1; a<n; a++) {
		for (int b=0; b<a; b++) {
			if (x[count] == '1') {
				edges[m][0] = a;
				edges[m][1] = b;
				m++;
				neigh[a] |= 1 << b;
				neigh[b] |= 1 << a;
			}
			count++;
		}
	}
}

void rstrip(char *s) {
    if (!s) return;
    char *end = s + strlen(s) - 1;
    while (end >= s && isspace((unsigned char)*end)) {
        *end = '\0';
        end--;
    }
}

int main(int argc, char* argv[]) {
	string g6s;
	char buffer[256];
	
	FILE *fin, *fout;
	fin = fopen(argv[1], "r");
	fout = fopen(argv[2], "w");

	while (fgets(buffer, sizeof(buffer), fin)) {
		rstrip(buffer);
		g6s = buffer;
		load_graph6(g6s);
		allVertices = (1 << n) - 1;
		bestPhi = m;
		bestMask = allVertices;
		search(1, allVertices, m, 0);
		fprintf(fout, "%d\n", bestPhi);
	}

	fclose(fin);
	fclose(fout);
	return 0;
}
