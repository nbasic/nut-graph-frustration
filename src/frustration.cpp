#include <cstdio>
#include <string>
#include <cassert>
#include <cstring>
#include <iostream>
#include <boost/program_options.hpp>

#include "config.h"

/*
 * Author: Nino Bašić <nino.basic@upr.si>
 *
 * This program computes the bipartite edge frustration of graphs given in graph6 format
 * (see https://users.cecs.anu.edu.au/~bdm/data/formats.txt for details on the graph6 format).
 * The bipartite edge frustration of a graph is the minimum number of edges whose removal
 * makes the graph bipartite; equivalently, it measures how far the graph is from being 
 * bipartite by eliminating all odd cycles with a minimum-size edge set.
 *
 * The program operates on files. It reads a sequence of graphs encoded in graph6 format from
 * an input file and writes, to an output file, one integer per graph giving its bipartite edge 
 * frustration value. Graphs are processed sequentially (so the entire input is not stored in
 * memory at once.) If file names are not give, it operates on stdin and stdout.
 *
 * Computing bipartite edge frustration is an NP-hard optimization problem. Consequently, the
 * algorithm used by the program has exponential-time complexity in the worst case, with running
 * time growing rapidly as the number of vertices increases. The program is therefore intended
 * for small graphs.
 *
 * Usage: ./frustration [-e|--edges] [input.g6 [output.fru]]
 *
 * Here input.g6 contains graphs in graph6 format, and output.fru will contain the bipartite edge
 * frustration values, one per input graph. The if the --edges switch is used, then the program
 * also outputs the frustrated edges.
 */

int n, m;
int edges[M_MAX][2];
word_t neigh[N_MAX];
word_t allVertices;
int bestPhi;
word_t bestMask;

bool printEdges;
std::string inputFile;
std::string outputFile;

void search(int v, word_t wMask, int whiteWhite, int blackBlack) {
	if (v == n) return;
	search(v + 1, wMask, whiteWhite, blackBlack);  // Vertex v remains white
	int loss = popcount(neigh[v] & wMask);
	int gain = popcount(neigh[v] & (wMask^allVertices));
	int phi = whiteWhite + blackBlack - loss + gain;
	int newMask = wMask^(1<<v);
	if (phi < bestPhi) { bestPhi = phi; bestMask = newMask; }
	search(v + 1, newMask, whiteWhite - loss, blackBlack + gain);  // Vertex v becomes black
}

void load_graph6(const std::string& g6s) {
	std::string x = "";
	n = g6s[0] - 63;
	m = 0;
	long unsigned int maxEdges = n * (n - 1) / 2;
	long unsigned int numChars = maxEdges / 6;
	if (maxEdges % 6 > 0) numChars++;
	assert(g6s.length() == numChars + 1);
	for (long unsigned int i=1; i<g6s.length(); i++) {
		std::string chunk = "";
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

void print_usage(char* progName, boost::program_options::options_description& desc) {
	std::cout << "Usage: " << progName << " [-e|--edges] [input [output]]\n\n";
    std::cout << desc << "\n";
}

int main(int argc, char* argv[]) {
	printEdges = false;
    // Define options
    boost::program_options::options_description desc("Options");
    desc.add_options()
        ("help,h", "display usage")
        ("edges,e", boost::program_options::bool_switch(&printEdges), "display frustrated edges")
        ("input",  boost::program_options::value<std::string>(&inputFile),  "input file")
        ("output", boost::program_options::value<std::string>(&outputFile), "output file");
    // Positional arguments
    boost::program_options::positional_options_description pos;
    pos.add("input", 1);
    pos.add("output", 1);
    boost::program_options::variables_map vm;
    try {    
        boost::program_options::store(boost::program_options::command_line_parser(argc, argv).options(desc).positional(pos).run(), vm);
        boost::program_options::notify(vm);
        if (vm.count("help")) {
        	print_usage(argv[0], desc);
            return 0;
        }
		FILE *fin = stdin, *fout = stdout;
		if (!inputFile.empty()) {
			fin = fopen(inputFile.c_str(), "r");
		}
		if (!outputFile.empty()) {
			fout = fopen(outputFile.c_str(), "w");
		}
		std::string g6s;
		char buffer[BUFFER_SIZE];
		while (fgets(buffer, sizeof(buffer), fin)) {
			rstrip(buffer);
			g6s = buffer;
			load_graph6(g6s);
			allVertices = (1 << n) - 1;
			bestPhi = m;
			bestMask = allVertices;
			search(1, allVertices, m, 0);
			fprintf(fout, "%d\n", bestPhi);
			if (printEdges) {
				bool firstEdge = true;
				for (int i=0; i<m; i++) {
					uint32_t uMask = 1 << edges[i][0];
					uint32_t vMask = 1 << edges[i][1];
					if (((bestMask & uMask) != 0) != ((bestMask & vMask) != 0)) continue;
					if (!firstEdge) fprintf(fout, " ");
					fprintf(fout, "%d %d", edges[i][0], edges[i][1]);
					firstEdge = false;
				}
				fprintf(fout, "\n");
			}
		}
		fclose(fin);
		fclose(fout);
    } catch (const std::exception& e) {
    	fprintf(stderr, "%s\n\n", e.what());
    	print_usage(argv[0], desc);
        return 1;
    }
	return 0;
}
