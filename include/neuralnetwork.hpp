#pragma once
#include "genome.hpp"
#include <vector>

struct incoming_edge {
	int source;
	float weight;

	incoming_edge(int s, float w) : source(s), weight(w) {}
};

struct Phenotype {
    std::vector<float> node_values;
    std::vector<int>   node_ids;
    std::vector<int>   edge_sources;
    std::vector<int>   edge_targets;
    std::vector<float> edge_weights;
};

Phenotype GetPhenotypeFromGenome(const Genome& genome);