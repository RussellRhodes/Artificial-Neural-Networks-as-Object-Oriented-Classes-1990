/***************** Adaptive Resonance Theory class definition *****************/

#ifndef ART_H
#define ART_H

#include "neuron.h"

    // global variables

extern unsigned int no_of_input_components;
extern double gain_1;
extern double gain_2;
extern double vigilance_factor;

    // ART Synapse structure

struct ART_Synapse
    {
    double bottom_up_weight;                    // Synapse bottom up weight value
    double top_down_weight;                     // Synapse top down weight value
    class ARTC_Neuron *comparison_body;         // ptr to the body of the neuron
    class ARTR_Neuron *recognition_body;        // ptr to the body of the neuron
    };

    // ART Comparison layer Neuron derived class definition

class ARTC_Neuron : public Neuron
    {
    friend class ARTR_Neuron;

//  private:                                    // for use by this class only
        double input_stimulus;                  // input stimulus
        double activation;                      // output activation

        void_synapse *link_new_synapse(Neuron *link, void_synapse *synapse);

    public:                                     // for use by all
        ARTC_Neuron(void);
        double activate(void);
        double get_activation(void);
        double set_stimulus(double value);

    };

    // ART Recognition layer Neuron derived class definition

class ARTR_Neuron : public Neuron
    {
    friend class ARTC_Neuron;

//  private:                                    // for use by this class only
        double activation;                      // output activation
        boolean inhibit_stimulus;               // flag to inhibit stimulus

    public:                                     // for use by all
        ARTR_Neuron(void);
        double activate(void);
        double get_activation(void);
        double get_stimulus(void);
        void reset(void);
        void train(void);

    friend ostream& operator << (ostream& os, ARTR_Neuron& neuron);
    friend istream& operator >> (istream& is, ARTR_Neuron& neuron);
    };

#endif
