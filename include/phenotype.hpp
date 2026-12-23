#pragma once
#include "genome.hpp"
#include <vector>
#include <tuple>
#include <deque>

class Phenotype {
	int phenotype_id;
	int source_nodes;
	int target_nodes;
	float weights;

	void GetPhenotypeFromGenome(Genome genome) {
        std::vector<int> bias_nodes;
        std::vector<int> in_nodes;
        std::vector<int> hidden_nodes;
        std::vector<int> output_nodes;

        int max_id = 0;
        for (const Neuron& neuron : genome.getNeurons()) {
            if (neuron.neuronId > max_id) {
                max_id = neuron.neuronId;
            }

            if (neuron.Type == NeuronType::bias) {
                bias_nodes.push_back(neuron.neuronId);
            }
            else if (neuron.Type == NeuronType::in) {
                in_nodes.push_back(neuron.neuronId);
            }
            else if (neuron.Type == NeuronType::hidden) {
                hidden_nodes.push_back(neuron.neuronId);
            }
            else {
                output_nodes.push_back(neuron.neuronId);
            }
        }                                                                              // separate the nodes in to each type
        std::vector<int> node_ids;
        node_ids.reserve(genome.m_neurons.size());
        node_ids.insert(node_ids.end(), bias_nodes.begin(), bias_nodes.end());
        node_ids.insert(node_ids.end(), in_nodes.begin(), in_nodes.end());
        node_ids.insert(node_ids.end(), hidden_nodes.begin(), hidden_nodes.end());
        node_ids.insert(node_ids.end(), output_nodes.begin(), output_nodes.end());    // sorted node IDs based on node types bias - in - hidden - out

        std::vector<int> id_to_index(max_id + 1, -1);
        for (int index = 0; index < static_cast<int>(node_ids.size()); ++index) {
            id_to_index[node_ids[index]] = index;
        }

        std::vector<int> in_degree(static_cast<int>(node_ids.size()), 0);
        std::vector<std::tuple<>> outgoing(static_cast<int>(node_ids.size()), (0, 0.0));
        std::vector<std::tuple<>> incoming(static_cast<int>(node_ids.size()), (0, 0.0));

        for (const Link& edge : genome.getLinks()) {
            if (not edge.enabled) {
                continue;
            }
            int target = id_to_index[edge.output_id];
            int source = id_to_index[edge.input_id];

            in_degree[target] += 1;
            outgoing[source] = (target);
            incoming[target] = ((source, edge.weight));
        }

        std::deque<auto> queue;

	};
};