#!/usr/bin/env sage
import sys
import networkx as nx

'''
Author: Nino Bašić <nino.basic@upr.si>

This program computes the bipartite edge frustration of planar graphs given in graph6 format 
(see https://users.cecs.anu.edu.au/~bdm/data/formats.txt for details on the graph6 format). 
There exists a polynomial-time algorithm for computing bipartite edge frustration of planar graphs.

The program operates on files. It outputs one integer per graph giving its bipartite edge frustration
value. Graphs are processed sequentially.

Usage: ./planar_frustration_graph6.py input.g6 output.fru
'''

def embedding_faces(emb):
    '''
    Enumerate all faces of a PlanarEmbedding.
    Returns a list of faces, each a list of vertices in cyclic order.
    '''
    seen = set()
    faces = []
    for u in emb:
        for v in emb[u]:
            if (u, v) in seen:
                continue
            face = emb.traverse_face(u, v)
            k = len(face)
            for i in range(k):
                seen.add((face[i], face[(i + 1) % k]))
            faces.append(face)
    return faces

def planar_dual_with_edge_map(emb):
    '''
    Given a PlanarEmbedding emb, return:
      (a) planar dual (nx.MultiGraph);
      (b) mapping of dual edges to original edges.
    '''
    faces = embedding_faces(emb)
    face_id = {i: face for i, face in enumerate(faces)}
    dart_to_face = {}
    for fid, face in face_id.items():
        k = len(face)
        for i in range(k):
            u = face[i]
            v = face[(i + 1) % k]
            dart_to_face[(u, v)] = fid
    dual = nx.Graph()
    dual.add_nodes_from(face_id.keys())
    dual_edge_to_original = {}
    seen_edges = set()
    for u, v in emb.edges():
        e = frozenset({u, v})
        if e in seen_edges:
            continue
        seen_edges.add(e)
        f1 = dart_to_face[(u, v)]
        f2 = dart_to_face[(v, u)]
        if f1 > f2:
            f1, f2 = f2, f1
        dual.add_edge(f1, f2)
        dual_edge_to_original[(f1, f2)] = (u, v)
    return dual, dual_edge_to_original

def odd_distance_graph(g):
    '''
    Given a graph g, construct the odd-distance graph h of g, i.e. a complete
    weighted graph whose vertices are all vertices of odd degree in g and the
    weight of an edge (u, v) in h is the length of a shortest u-v path in g.

    In addition, a dictionary mapping each edge (u, v) of h to the
    corresponding list of edges forming a shortest u-v path in g is returned.
    '''
    h = nx.Graph()
    edge_to_path = {}
    odd_vertices = sorted([v for v, d in g.degree() if d % 2 == 1])
    for i, u in enumerate(odd_vertices):
        for v in odd_vertices[i+1:]:
            path_nodes = nx.shortest_path(g, source=u, target=v, weight='weight')
            path_edges = list(zip(path_nodes[:-1], path_nodes[1:]))
            path_edges = [tuple(sorted(e)) for e in path_edges]
            h.add_edge(u, v, weight=len(path_edges))
            edge_to_path[(u, v)] = path_edges
    return h, edge_to_path

def planar_frustration(g):
    '''
    Return the list of frustrated edges (that realise bipartite edge frustration)
    of a planar graph. The function uses polynomial-time algorithm from 
    
    F. Hadlock, Finding a maximum cut of a planar graph in polynomial time,
    SIAM J. Comput. 4 (1975), 221-225, doi:10.1137/0204019.

    First, the function finds a planar embedding using the networkx library.
    Then it constructs the weighted odd-distance graph and finds a maximum-matching,
    as described in the reference above.
    '''
    is_planar, embedding = nx.check_planarity(g)
    assert is_planar
    pd, m = planar_dual_with_edge_map(embedding)
    h, m2 = odd_distance_graph(pd)
    for u, v, d in h.edges(data=True):
        d['weight'] = -d['weight']
    matching = nx.algorithms.matching.max_weight_matching(h, maxcardinality=True)
    matching = [tuple(sorted(e)) for e in matching]
    fru_dual = [e for edges in matching for e in m2[edges]]
    fru = [m[e] for e in fru_dual]
    return fru

if __name__ == '__main__':

    fin = open(sys.argv[1], 'rt')
    fout = open(sys.argv[2], 'wt')

    for line in fin:
        g6s = line.strip()
        g = nx.from_graph6_bytes(g6s.encode())
        fru = planar_frustration(g)    
        phi = len(fru)
        print(phi, file=fout)

    fin.close()
    fout.close()
