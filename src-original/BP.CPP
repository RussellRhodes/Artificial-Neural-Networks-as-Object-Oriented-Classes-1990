/***************** Back Propagation neuron class methods *********************/

#include <stream.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "bp.h"

    // define and set default values for global variables

double learning_rate = 0.25;
double momentum_constant = 0.90;
// --------------------------------------------------------------------------

    // global functions for use in this module

static double random(void)
    {
    #if 0
    +===============================================================+
    |  NAME : random                                                |
    +---------------------------------------------------------------+
    |  PARAMETERS : none                                            |
    +---------------------------------------------------------------+
    |  RETURNS : double non zero random number between 0.0 and 0.1  |
    +---------------------------------------------------------------+
    |  SYNOPSIS : returns above for weight assignment               |
    +===============================================================+
    #endif

    return (((double)rand() + 1.0)/ 327690.0);
    }
// --------------------------------------------------------------------------

void_synapse *BP_Neuron::link_new_synapse(Neuron *link, void_synapse *synapse)
    {
    #if 0
    +====================================================================+
    |  NAME : link_new_synapse                                           |
    +--------------------------------------------------------------------+
    |  PARAMETERS : Neuron to link to and ptr to new synapse             |
    +--------------------------------------------------------------------+
    |  RETURNS : pointer to newly created synapse, or NULL if fails      |
    +--------------------------------------------------------------------+
    |  SYNOPSIS : This is the BP version of this virtual function which  |
    |             creates a new BP_Synapse links it in and sets up some  |
    |             default values.                                        |
    |                                                                    |
    +====================================================================+
    #endif

    BP_Synapse *ptr, *new_ptr;

    if ((new_ptr = new BP_Synapse) == NULL)                 // create new synapse
        neural_error(FATAL, OUT_OF_MEMORY, 101);            // error if NULL
    else                                                    // else pass to parent
        ptr = (BP_Synapse *)Neuron::link_new_synapse(link, new_ptr);

    if (ptr != NULL)                                        // if new synapse valid
        {
        ptr->weight = random();                             // set up random weight
        ptr->last_weight_change = 0;                        // zero wieght change
        ptr->axon_body = this;                              // set up ptr to axons' neuron
        ptr->dendrite_body = (BP_Neuron *)link;             // set up ptr to link neuron
        }

    return (ptr);
    }
// --------------------------------------------------------------------------

inline double BP_Neuron::transfer(double value)
    {
    #if 0
    +===================================================================+
    |  NAME : transfer                                                  |
    +-------------------------------------------------------------------+
    |  PARAMETERS : value to transfer                                   |
    +-------------------------------------------------------------------+
    |  RETURNS : transfered value                                       |
    +-------------------------------------------------------------------+
    |  SYNOPSIS : This is the transfer function that transfers the net  |
    |             input stimulus to the neuron to its output.           |
    |                                                                   |
    +===================================================================+
    #endif

    double ret;

        // tanh transfer function

    ret = 0.5 + tanh(value);

    return(ret);
    }
// --------------------------------------------------------------------------

inline double BP_Neuron::transfer_derivative(double value)
    {
    #if 0
    +=======================================================================+
    |  NAME : transfer_derivative                                           |
    +-----------------------------------------------------------------------+
    |  PARAMETERS : value to act upon                                       |
    +-----------------------------------------------------------------------+
    |  RETURNS : result of action                                           |
    +-----------------------------------------------------------------------+
    |  SYNOPSIS : The action of this function produces the derivative of    |
    |             transfer function. The value passed is the result of the  |
    |             transfer function and the value returned is the           |
    |             derivative of the original value passed to the transfer   |
    |             function.                                                 |
    |                                                                       |
    |             ie.   if y = f(x)  and f() = transfer()                   |
    |                   then if r = transfer_derivative(y)                  |
    |                   r = f'(x)                                           |
    |                                                                       |
    +=======================================================================+
    #endif

    double ret;

        // tanh transfer function

    ret = 1 - (value - 0.5) * (value - 0.5);

    return(ret);
    }
// --------------------------------------------------------------------------

BP_Neuron::BP_Neuron(void)
    {
    #if 0
    +=======================================================================+
    |  NAME : BP_Neuron                                                     |
    +-----------------------------------------------------------------------+
    |  PARAMETERS : none                                                    |
    +-----------------------------------------------------------------------+
    |  RETURNS : nothing                                                    |
    +-----------------------------------------------------------------------+
    |  SYNOPSIS : BP_Neuron class constructer, NB. the parent constucter    |
    |             is also automatically called when a BP_Neuron is created  |
    +=======================================================================+
    #endif

    bias = random();                                        // set random value for bias
    last_bias_change = 0;                                   // clear last bias change
    delta = 0;
    }
// --------------------------------------------------------------------------

double BP_Neuron::activate(void)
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

        // calculate stimulus from all dendrites synapses

    for (i = 0 ; i < no_of_dendrites ; i++)
        stimulus = (i == 0 ? 0.0 : stimulus) +
                   ((BP_Synapse **)dendrite)[i]->weight *
                   ((BP_Synapse **)dendrite)[i]->axon_body->activation;

        // calculate activation value

    activation = transfer(stimulus + bias);

    return (activation);
    }
// --------------------------------------------------------------------------

double BP_Neuron::train(double target = 0.0)
    {
    #if 0
    +======================================================================+
    |  NAME : train                                                        |
    +----------------------------------------------------------------------+
    |  PARAMETERS : target value (only used for output neurons)            |
    +----------------------------------------------------------------------+
    |  RETURNS : current error value between target and actual activation  |
    +----------------------------------------------------------------------+
    |  SYNOPSIS : Trains the weights in the synapses to make the actual    |
    |             activation of the neuron closer to the required value.   |
    +======================================================================+
    #endif

    short i;
    double error, weight_change;

        // calculate error value for neuron

    if (no_of_axon_synapses > 0)
        {
            // if hidden unit then value is calculated
            // from axon synapse delta values

        error = 0.0;

        for (i = 0 ; i < no_of_axon_synapses ; i++)
            error += (((BP_Synapse **)axon_synapse)[i]->weight -
                      ((BP_Synapse **)axon_synapse)[i]->last_weight_change) *
                     ((BP_Synapse **)axon_synapse)[i]->dendrite_body->delta;
        }
    else                                                    // output unit
        error = target - activation;

        // calculate 'delta' value

    delta = error * transfer_derivative(activation);

        // train all dendrite synapses

    for (i = 0 ; i < no_of_dendrites ; i++)
        {
            // calculate weight change

        weight_change = learning_rate * delta *
                        ((((BP_Synapse **)dendrite)[i]->weight *
                        ((BP_Synapse **)dendrite)[i]->axon_body->activation) /
                        ((BP_Synapse **)dendrite)[i]->weight) +
                        momentum_constant *
                        ((BP_Synapse **)dendrite)[i]->last_weight_change;

            // save change and add change to weight

        ((BP_Synapse **)dendrite)[i]->last_weight_change = weight_change;
        ((BP_Synapse **)dendrite)[i]->weight += weight_change;
        }

        // calculate change for bias weight

    weight_change = learning_rate * delta +
                    momentum_constant * last_bias_change;

        // save and add change to bias

    last_bias_change = weight_change;
    bias += weight_change;

    return(error);
    }
// --------------------------------------------------------------------------

double BP_Neuron::get_activation(void)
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
    +========================================+
    #endif

    return (activation);
    }
// --------------------------------------------------------------------------

void BP_Neuron::set_stimulus(double value)
    {
    #if 0
    +=======================================================+
    |  NAME : set_stimulus                                  |
    +-------------------------------------------------------+
    |  PARAMETERS : value of required stimulus              |
    +-------------------------------------------------------+
    |  RETURNS : nothing                                    |
    +-------------------------------------------------------+
    |  SYNOPSIS : Sets stimulus of input (fan out) neuron.  |
    +=======================================================+
    #endif

    stimulus = value;
    }
// --------------------------------------------------------------------------

ostream& operator << (ostream& os, BP_Neuron& neuron)
    {
    #if 0
    +================================================================+
    |  NAME : operator <<                                            |
    +----------------------------------------------------------------+
    |  PARAMETERS : ostream and neuron                               |
    +----------------------------------------------------------------+
    |  RETURNS : ostream                                             |
    +----------------------------------------------------------------+
    |  SYNOPSIS : Sends all weights and bias for neuron to ostream.  |
    +================================================================+
    #endif

    short i;
    char *type;

        // get type of neuron and output

    type = (neuron.no_of_axon_synapses > 0 && neuron.no_of_dendrites > 0) ?
           "Hidden" : (neuron.no_of_axon_synapses > 0 ? "Input" : "Output");

    os << type;

        // output all weights

    for (i = 0 ; i < neuron.no_of_dendrites ; i++)
        os << " " << i << " : " << ((BP_Synapse **)neuron.dendrite)[i]->weight;

        // and bias weight

    os << " Bias : " << neuron.bias << "\r\n";

    return (os);
    }
// --------------------------------------------------------------------------

istream& operator >> (istream& is, BP_Neuron& neuron)
    {
    #if 0
    +============================================================+
    |  NAME : operator >>                                        |
    +------------------------------------------------------------+
    |  PARAMETERS : istream and neuron                           |
    +------------------------------------------------------------+
    |  RETURNS : istream                                         |
    +------------------------------------------------------------+
    |  SYNOPSIS : gets weights output via ostream from istream.  |
    +============================================================+
    #endif

    short i, fields;
    char c, buffer[80];

        // input all weights

    for (i = 0 ; i < neuron.no_of_dendrites ; i++)
        {
        is.get(buffer, 80, ':');                                    // skip til next ':'
        is.get(c);                                                  // and skip ':'
        is >> ((BP_Synapse **)neuron.dendrite)[i]->weight;          // get weight
        }

        // and bias

    is.get(buffer, 80, ':');                                        // skip til next ':'
    is.get(c);                                                      // and skip ':'
    is >> neuron.bias;                                              // get bias

    is.get(buffer, 80);                                             // skip til '\n'
    is.get(c);                                                      // and skip '\n'

    return (is);
    }
//-------------------------- END OF FILE ----------------------------------
