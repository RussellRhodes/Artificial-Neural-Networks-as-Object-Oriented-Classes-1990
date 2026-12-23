/***************** ART Neual Network Class Definition *****************/

#ifndef ART_NET_H
#define ART_NET_H

#include "ART.H"

#define NO_MATCH_FOUND      -1
#define NO_WINNER_FOUND     -2
#define NO_MORE_NEURONS     -3

class ART_Network
    {
//  private:
        short no_of_outputs;                    // current number of output neurons
        ARTC_Neuron *input_layer;               // input (comparison) layer
        ARTR_Neuron **output_layer;             // output (recognition) layer

        short new_output_neuron(void);          // creates new output neuron

    public:
        ART_Network(short no_of_inputs, short default_outputs = 0);
        ~ART_Network(void);
        inline short no_of_catagories(void) { return (no_of_outputs); };
        short activate(double input_vector[], double vigilance_value = 1.0);
        short train(double input_vector[], double vigilance_value = 1.0);

        friend ostream& operator << (ostream& os, ART_Network& net);
        friend istream& operator >> (istream& is, ART_Network& net);
    };

#endif
