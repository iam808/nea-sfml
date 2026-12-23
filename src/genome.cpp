#include "genome.hpp"
#include <fstream>
#include <sstream>
#include <format>
#include <stdexcept>


Genome::Genome(int id, std::vector<Neuron> neurons, std::vector<Link> links)
    : m_genome_id(id), m_neurons(std::move(neurons)), m_links(std::move(links)) {
}

std::string Genome::getDNA() const {
    std::string dna = std::format("G {} {} {} {} {}\n", m_genome_id, m_neurons.size(), m_links.size(), m_name, m_desc);

    for (const auto& neuron : m_neurons) {
        dna += std::format("N {} {} {} {}\n",
            neuron.neuron_id,
            static_cast<NeuronType>(neuron.type),
            neuron.bias,
            neuron.activation.index()
        );
    }

    for (const auto& link : m_links) {
        dna += std::format("E {} {} {} {}\n",
            link.input_id,
            link.output_id,
            link.weight,
            link.enabled ? 1 : 0,
        );
    }
    return dna;
}

bool Genome::saveToFile(const std::string& filepath) const {
    std::ofstream outfile(filepath);
    if (!outfile.is_open()) return false;

    outfile << getDNA();
    return true;
}

Genome Genome::loadFromFile(const std::string& filepath) {
    std::ifstream infile(filepath);
    if (!infile.is_open()) {
        throw std::runtime_error("Failed to open genome file: " + filepath);
    }

    std::string line;
    int genome_id = 0;
    int num_neurons = 0;
    int num_links = 0;

    std::vector<Neuron> neurons;
    std::vector<Link> links;

    while (std::getline(infile, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        char type;
        ss >> type;

        if (type == 'G') {
            ss >> genome_id >> num_neurons >> num_links;
            neurons.reserve(num_neurons);
            links.reserve(num_links);
        }
        else if (type == 'N') {
            int id, neuron_type_int, act_index;
            double bias;
            ss >> id >> neuron_type_int >> bias >> act_index;

            Activation activation;
            neurons.push_back({ id, static_cast<NeuronType>(neuron_type_int), bias, activation });
        }
        else if (type == 'E') {
            int in, out, enabled;
            double weight;
            ss >> in >> out >> weight >> enabled;
            links.push_back({ in, out, weight, enabled == 1});
        }
    }

    return Genome(genome_id, neurons, links);
}