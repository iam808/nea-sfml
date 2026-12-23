#pragma once

#include <vector>
#include <string>
#include <cmath>
#include <variant>

struct Empty {
    double operator()(double x) const { return x; } // no change
};

struct Sigmoid {
    double p = 1.0;
    double operator()(double x) const { return 1.0 / (1.0 + std::exp(-x / p)); } // the logistic sigmoid function 1/(1+e^-x)
};

struct ReLU {
    double operator()(double x) const { return std::max(0.0, x); } // 0 or mroe
};

struct Threshold {
    double operator()(double x) const { return x >= 0.0; } // is operator more than 0
};

struct Sine {
    double operator()(double x) const { return std::sin(x); } // sine wave
};

struct HyperTan {
    double operator()(double x) const { return std::tanh(x); } // smooth graph from -1 to 1 
};

using Activation = std::variant<Empty, Sigmoid, ReLU, Threshold>;

enum class NeuronType { in, out, hidden, bias };

struct Neuron {             // NEURON
    int neuronId;
    NeuronType Type;
    double Bias;
    Activation ActivationValue;
};

struct Link {               // LINK
    int input_id;
    int output_id;
    double weight;
    bool enabled;
};

class Genome {              // GENOEM
    int m_genome_id;
    std::vector<Neuron> m_neurons;
    std::vector<Link> m_links;
    std::string m_name;
    std::string m_desc;

public:
    Genome(int id, std::vector<Neuron> neurons, std::vector<Link> links);

    std::string getDNA() const; // get DNA 

    bool saveToFile(const std::string& filepath) const; // saves DNA to file

    static Genome loadFromFile(const std::string& filepath); // loads DNA from file

    // inline getters
    int getId() const { return m_genome_id; }
    const std::vector<Neuron>& getNeurons() const { return m_neurons; }
    const std::vector<Link>& getLinks() const { return m_links; }
};
