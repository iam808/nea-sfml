#include "neuralnetwork.hpp"
#include <queue>

Phenotype GetPhenotypeFromGenome(const Genome& genome) {
    Phenotype phenotype;
    std::vector<int> bias_nodes;
    std::vector<int> in_nodes;
    std::vector<int> hidden_nodes;
    std::vector<int> output_nodes;

    int max_id = 0;
    for (const Neuron& neuron : genome.getNeurons()) {
        if (neuron.neuron_id > max_id) {
            max_id = neuron.neuron_id;
        }

        if (neuron.type == NeuronType::bias) {
            bias_nodes.push_back(neuron.neuron_id);
        }
        else if (neuron.type == NeuronType::in) {
            in_nodes.push_back(neuron.neuron_id);
        }
        else if (neuron.type == NeuronType::hidden) {
            hidden_nodes.push_back(neuron.neuron_id);
        }
        else {
            output_nodes.push_back(neuron.neuron_id);
        }
    }

    std::vector<int> node_ids;
    node_ids.reserve(genome.getNeurons().size());
    node_ids.insert(node_ids.end(), bias_nodes.begin(), bias_nodes.end());
    node_ids.insert(node_ids.end(), in_nodes.begin(), in_nodes.end());
    node_ids.insert(node_ids.end(), hidden_nodes.begin(), hidden_nodes.end());
    node_ids.insert(node_ids.end(), output_nodes.begin(), output_nodes.end());

    std::vector<int> id_to_index(max_id + 1, -1);
    for (int index = 0; index < static_cast<int>(node_ids.size()); ++index) {
        id_to_index[node_ids[index]] = index;
    }

    std::vector<int> in_degree(static_cast<int>(node_ids.size()), 0);
    std::vector<std::vector<int>> outgoing(node_ids.size());
    std::vector<std::vector<incoming_edge>> incoming(node_ids.size());

    for (const Link& edge : genome.getLinks()) {
        if (!edge.enabled) { continue; }
        int target = id_to_index[edge.output_id];
        int source = id_to_index[edge.input_id];

        in_degree[target]++;
        outgoing.at(source).push_back(target);
        incoming.at(target).push_back(incoming_edge(source, edge.weight));
    }

    std::queue<int> queue;
    for (size_t i = 0; i < node_ids.size(); ++i) {
        if (in_degree[i] == 0) {
            queue.push(static_cast<int>(i));
        }
    }

    std::vector<int> sorted_node_indices;
    sorted_node_indices.reserve(node_ids.size());

    while (!queue.empty()) {
        int curr = queue.front();
        queue.pop();
        sorted_node_indices.push_back(curr);

        for (int tgt : outgoing[curr]) {
            in_degree[tgt]--;
            if (in_degree[tgt] == 0) {
                queue.push(tgt);
            }
        }
    }

    phenotype.edge_sources.reserve(genome.getLinks().size());
    phenotype.edge_targets.reserve(genome.getLinks().size());
    phenotype.edge_weights.reserve(genome.getLinks().size());

    for (int tgt : sorted_node_indices) {
        for (const auto& _edge : incoming[tgt]) {
            phenotype.edge_sources.push_back(_edge.source);
            phenotype.edge_targets.push_back(tgt);
            phenotype.edge_weights.push_back(_edge.weight);
        }
    }

    return phenotype;
}