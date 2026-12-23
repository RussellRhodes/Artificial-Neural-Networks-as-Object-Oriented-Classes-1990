/***************** Adaptive Resonance Therory neuron class methods ***************/

#include <stream.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "art.h"

#define L_CONSTANT      2.0

    // define and set default values for global variables

unsigned int no_of_input_components = 0;
double gain_1 = 1.0;
double gain_2 = 0.0;
double vigilance_factor = 1.0;
// --------------------------------------------------------------------------

void_synapse *ARTC_Neuron::link_new_synapse(Neuron *link, void_synapse *synapse)
    {
    #if 0
    +=====================================================================+
    |  NAME : link_new_synapse                                            |
    +---------------------------------------------------------------------+
    |  PARAMETERS : Neuron to link to and ptr to new synapse              |
    +---------------------------------------------------------------------+
    |  RETURNS : pointer to newly created synapse, or NULL if fails       |
    +---------------------------------------------------------------------+
    |  SYNOPSIS : This is the ART version of this virtual function which  |
    |             creates a new ART_Synapse links it in and sets up some  |
    |             default values.                                         |
    |                                                                     |
    +=====================================================================+
    #endif

    ART_Synapse *ptr, *new_ptr;

    if ((new_ptr = new ART_Synapse) == NULL)                // create new synapse
        neural_error(FATAL, OUT_OF_MEMORY, 201);            // error if NULL
    else                                                    // else pass to parent
        ptr = (ART_Synapse *)Neuron::link_new_synapse(link, new_ptr);

    if (ptr != NULL)                                        // if new synapse valid
        {                                                   // set bottom up weight
        ptr->bottom_up_weight = fabs((double)(rand() + 1) / 32769.0) *
                                        L_CONSTANT / (L_CONSTANT - 1.0 +
no_of_input_components);
        ptr->top_down_weight = 1.0;                         // set top down wieght
        ptr->comparison_body = this;                        // set up ptr to body of neuron
        ptr->recognition_body = (ARTR_Neuron *)link;        // set up ptr to body
        }

    return (ptr);
    }
// --------------------------------------------------------------------------

ARTC_Neuron::ARTC_Neuron(void)
    {
    #if 0
    +=======================================================================+
    |  NAME : ARTC_Neuron                                                   |
    +-----------------------------------------------------------------------+
    |  PARAMETERS : none                                                    |
    +-----------------------------------------------------------------------+
    |  RETURNS : nothing                                                    |
    +-----------------------------------------------------------------------+
    |  SYNOPSIS : ARTC_Neuron class constructer, NB. the parent constucter  |
    |             is automatically called when a ARTC_Neuron is created.    |
    +=======================================================================+
    #endif

    input_stimulus = 0.0;                                   // clear input stimulus
    activation = 0.0;                                       // clear activation
    }
// --------------------------------------------------------------------------

double ARTC_Neuron::activate(void)
    {
    #if 0
    +============================================================+
    |  NAME : activate                                           |
    +------------------------------------------------------------+
    |  PARAMETERS : none                                         |
    +------------------------------------------------------------+
    |  RETURNS : neurons activation value                        |
    +------------------------------------------------------------+
    |  SYNOPSIS : Activates neuron and returns activation value  |
    +============================================================+
    #endif

    short i;
    double stimulus;

        // get input stimulus and gain 1 value

    stimulus = input_stimulus + gain_1;

        // calculate stimulus from all axon synapses

    for (i = 0 ; i < no_of_axon_synapses ; i++)
        stimulus += ((ART_Synapse **)axon_synapse)[i]->top_down_weight *
                    ((ART_Synapse **)axon_synapse)[i]->recognition_body->activation;

        // calculate activation value

    activation = (stimulus >= 2.0) ? 1.0 : 0.0;
    return (activation);
    }
// --------------------------------------------------------------------------

double ARTC_Neuron::get_activation(void)
    {
    #if 0
    +========================================+
    |  NAME : get_activation                 |
    +----------------------------------------+
    |  PARAMETERS : none                     |
    +----------------------------------------+
    |  RETURNS : activation value of neuron  |
    +----------------------------------------+
    |  SYNOPSIS : As above                   |
    |                                        |
    +========================================+
    #endif

    return (activation);
    }
// --------------------------------------------------------------------------

double ARTC_Neuron::set_stimulus(double value)
    {
    #if 0
    +===========================================+
    |  NAME : set_stimulus                      |
    +-------------------------------------------+
    |  PARAMETERS : value of required stimulus  |
    +-------------------------------------------+
    |  RETURNS : input stimulus                 |
    +-------------------------------------------+
    |  SYNOPSIS : Sets input stimulus           |
    |                                           |
    +===========================================+
    #endif

    input_stimulus = value;

    return (input_stimulus);
    }
// --------------------------------------------------------------------------

ARTR_Neuron::ARTR_Neuron(void)
    {
    #if 0
    +=======================================================================+
    |  NAME : ARTR_Neuron                                                   |
    +-----------------------------------------------------------------------+
    |  PARAMETERS : none                                                    |
    +-----------------------------------------------------------------------+
    |  RETURNS : nothing                                                    |
    +-----------------------------------------------------------------------+
    |  SYNOPSIS : ARTR_Neuron class constructer, NB. the parent constucter  |
    |             is automatically called when a ARTR_Neuron is created.    |
    |                                                                       |
    +=======================================================================+
    #endif

    activation = 0.0;                                       // clear activation
    inhibit_stimulus = false;                               // reset inhibit flag
    }
// --------------------------------------------------------------------------

double ARTR_Neuron::activate(void)
    {
    #if 0
    +============================================================+
    |  NAME : activate                                           |
    +------------------------------------------------------------+
    |  PARAMETERS : none                                         |
    +------------------------------------------------------------+
    |  RETURNS : neurons activation value                        |
    +------------------------------------------------------------+
    |  SYNOPSIS : Activates neuron and returns activation value  |
    +============================================================+
    #endif

    if (gain_2 == 0.0)
        {
        activation = 0.0;
        inhibit_stimulus = false;
        }
    else
        activation = 1.0;

    return (activation);
    }
// --------------------------------------------------------------------------

double ARTR_Neuron::get_activation(void)
    {
    #if 0
    +========================================+
    |  NAME : get_activation                 |
    +----------------------------------------+
    |  PARAMETERS : none                     |
    +----------------------------------------+
    |  RETURNS : activation value of neuron  |
    +----------------------------------------+
    |  SYNOPSIS : As above                   |
    |                                        |
    +========================================+
    #endif

    return (activation);
    }
// --------------------------------------------------------------------------

double ARTR_Neuron::get_stimulus(void)
    {
    #if 0
    +==================================+
    |  NAME : get_stimulus             |
    +----------------------------------+
    |  PARAMETERS : none               |
    +----------------------------------+
    |  RETURNS : input stimulus        |
    +----------------------------------+
    |  SYNOPSIS : Gets input stimulus  |
    |                                  |
    +==================================+
    #endif

    short i;
    double stimulus;

    stimulus = 0.0;

    if (!inhibit_stimulus)  // calculate stimulus from all dendrites synapses
        for (i = 0 ; i < no_of_dendrites ; i++)
            stimulus += ((ART_Synapse **)dendrite)[i]->bottom_up_weight *
                        ((ART_Synapse **)dendrite)[i]->comparison_body->activation;

    return (stimulus);
    }
// --------------------------------------------------------------------------

void ARTR_Neuron::train(void)
    {
    #if 0
    +======================================================================+
    |  NAME : train                                                        |
    +----------------------------------------------------------------------+
    |  PARAMETERS : none                                                   |
    +----------------------------------------------------------------------+
    |  RETURNS : current error value between target and actual activation  |
    +----------------------------------------------------------------------+
    |  SYNOPSIS : Trains the weights in the synapses to make them closer   |
    |             to the input vector recognised                           |
    +======================================================================+
    #endif

    short i;
    double sum;

    sum = 0.0;

        // calculate sum of all comparison input components

    for (i = 0 ; i < no_of_dendrites ; i++)
        sum += ((ART_Synapse **)dendrite)[i]->comparison_body->activation;

        // train weights

    for (i = 0 ; i < no_of_dendrites ; i++)
        {
            // set bottom up weights

        ((ART_Synapse **)dendrite)[i]->bottom_up_weight =
                (L_CONSTANT *
                 ((ART_Synapse **)dendrite)[i]->comparison_body->activation) /
                (L_CONSTANT - 1.0 + sum);

            // set top down weights

        if (((ART_Synapse **)dendrite)[i]->comparison_body->activation == 0.0)
            ((ART_Synapse **)dendrite)[i]->top_down_weight = 0.0;
        }
    }
// --------------------------------------------------------------------------

void ARTR_Neuron::reset(void)
    {
    #if 0
    +===========================================+
    |  NAME : reset                             |
    +-------------------------------------------+
    |  PARAMETERS : none                        |
    +-------------------------------------------+
    |  RETURNS : nothing                        |
    +-------------------------------------------+
    |  SYNOPSIS : Sets inhibit flag for neuron  |
    |                                           |
    +===========================================+
    #endif

    inhibit_stimulus = true;
    activation = 0.0;
    }
// --------------------------------------------------------------------------

ostream& operator << (ostream& os, ARTR_Neuron& neuron)
    {
    #if 0
    +=====================================================+
    |  NAME : operator <<                                 |
    +-----------------------------------------------------+
    |  PARAMETERS : ostream & neuron referance            |
    +-----------------------------------------------------+
    |  RETURNS : ostream referance                        |
    +-----------------------------------------------------+
    |  SYNOPSIS : Save all weights for neuron to ostream  |
    +=====================================================+
    #endif

    short i;

    for (i = 0 ; i < neuron.no_of_dendrites ; i++)
        {
        os << " " << i << " : " <<
            ((ART_Synapse **)neuron.dendrite)[i]->bottom_up_weight;
        os << " " << i << " : " <<
            ((ART_Synapse **)neuron.dendrite)[i]->top_down_weight;
        }

    return (os);
    }
// --------------------------------------------------------------------------

istream& operator >> (istream& is, ARTR_Neuron& neuron)
    {
    #if 0
    +=================================================================+
    |  NAME : operator >>                                             |
    +-----------------------------------------------------------------+
    |  PARAMETERS : istream & neuron referance                        |
    +-----------------------------------------------------------------+
    |  RETURNS : istream referance                                    |
    +-----------------------------------------------------------------+
    |  SYNOPSIS : loads weights previously output by the << operator  |
    +=================================================================+
    #endif

    short i;
    char c, buffer[80];

        // input all weights

    for (i = 0 ; i < neuron.no_of_dendrites ; i++)
        {
        is.get(buffer, 80, ':');                            // skip til next ':'
        is.get(c);                                          // and skip ':'
        is >> ((ART_Synapse **)neuron.dendrite)[i]->bottom_up_weight;

        is.get(buffer, 80, ':');                            // skip til next ':'
        is.get(c);                                          // and skip ':'
        is >> ((ART_Synapse **)neuron.dendrite)[i]->top_down_weight;
        }

    return (is);
    }
//-------------------------- END OF FILE ----------------------------------
