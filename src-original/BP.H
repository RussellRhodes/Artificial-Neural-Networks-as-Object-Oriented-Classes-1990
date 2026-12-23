/********************* Back Propagation class definition *************************/

#ifndef BP_H
#define BP_H

#include "neuron.h"

    // global variables

extern double momentum_constant;
extern double learning_rate;

    // Back propagation Synapse structure

struct BP_Synapse
    {
    double weight;                              // Synapse link weight value
    double last_weight_change;                  // value of last change in weight
    class BP_Neuron *axon_body;                 // ptr to the axons' body
    class BP_Neuron *dendrite_body;             // ptr to the dendrites' body
    };

    // Back Propagation Neuron derived class definition

class BP_Neuron : public Neuron
    {
//  private:                                    // for use by this class only
        double stimulus;                        // input stimulus
        double activation;                      // output activation
        double bias;                            // Neuron Bias value
        double last_bias_change;                // value of last change in bias
        double delta;                           // delta value for neuron

        void_synapse *link_new_synapse(Neuron *link, void_synapse *synapse);
        double transfer(double value);
        double transfer_derivative(double value);

    public:                                     // for use by all
        BP_Neuron(void);
        double activate(void);
        double train(double target = 0.0);
        double get_activation(void);
        void set_stimulus(double value);

    friend ostream& operator << (ostream& os, BP_Neuron& neuron);
    friend istream& operator >> (istream& is, BP_Neuron& neuron);
    };

#endif
