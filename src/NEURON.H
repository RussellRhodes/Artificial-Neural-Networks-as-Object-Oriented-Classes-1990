/********************* Simple neuron base class definition *************************/

#ifndef NEURON_H
#define NEURON_H

#include <cstddef>                              // NULL
#include <iostream>

using std::cin;
using std::cout;
using std::istream;
using std::ostream;

    // definitions etc for use by Neuron types

typedef     bool        boolean;                // set up boolean type
typedef     void        void_synapse;           // void synapse type

#define     FATAL       false                   // defines for neural error
#define     RECOVER     true
#define     OUT_OF_MEMORY   1
#define     VOID_SYNAPSE    2

    // prototypes

void neural_error(boolean recover, short errorcode, short position);

    // Neuron base class definition

class Neuron
    {
    protected:                                      // for derived classes only
        short no_of_dendrites;
        void_synapse **dendrite;                    // array of synapse ptrs
        short no_of_axon_synapses;
        void_synapse **axon_synapse;                // array of axon synapses ptrs

        void_synapse *link_new_dendrite(void_synapse *synapse);
        virtual void_synapse *link_new_synapse(Neuron *link,
                                               void_synapse *synapse);

    public:                                         // for anyone
        Neuron(void);
        virtual ~Neuron(void);
        Neuron& operator <= (Neuron &link);

    };

#endif
