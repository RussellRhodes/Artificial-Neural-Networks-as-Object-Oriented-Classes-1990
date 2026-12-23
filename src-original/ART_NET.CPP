/***************** ART Neural Network Class methods *****************/

#include <stream.h>
#include <math.h>
#include <stdlib.h>
#include "art_net.h"

// --------------------------------------------------------------------------

ART_Network::ART_Network(short no_of_inputs, short default_outputs = 0)
    {
    #if 0
    +============================================================+
    |  NAME : ART_Network                                        |
    +------------------------------------------------------------+
    |  PARAMETERS : no of inputs required for network            |
    +------------------------------------------------------------+
    |  RETURNS : nothing                                         |
    +------------------------------------------------------------+
    |  SYNOPSIS : Class constructor, initialises class variable  |
    +============================================================+
    #endif

    short i, ret;

        // create input layer

    input_layer = new ARTC_Neuron[no_of_inputs];
    no_of_input_components = no_of_inputs;

    no_of_outputs = 0;
    output_layer = NULL;

        // create output neurons

    for(ret = i = 0 ; i < default_outputs && ret != NO_MORE_NEURONS ; i++)
        ret = new_output_neuron();
    }
// --------------------------------------------------------------------------

ART_Network::~ART_Network(void)
    {
    #if 0
    +=========================================================+
    |  NAME : ~ART_Network                                    |
    +---------------------------------------------------------+
    |  PARAMETERS : none                                      |
    +---------------------------------------------------------+
    |  RETURNS : nothing                                      |
    +---------------------------------------------------------+
    |  SYNOPSIS : Class destructor, frees of any memory used  |
    +=========================================================+
    #endif

    short i;

        // free input neurons

    delete [no_of_input_components]input_layer;

        // free of all output neurons

    for (i = 0 ; i < no_of_outputs ; i++)
        delete (output_layer[i]);

    if (output_layer)
        free(output_layer);
    }
// --------------------------------------------------------------------------

short ART_Network::train(double input_vector[], double vigilance_value = 1.0)
    {
    #if 0
    +====================================================================+
    |  NAME : train                                                      |
    +--------------------------------------------------------------------+
    |  PARAMETERS : input_vector to train and vigilance level            |
    +--------------------------------------------------------------------+
    |  RETURNS : number of winning neuron from zero up, or ...           |
    |                                                                    |
    |             NO_WINNER_FOUND - if a suitable winning neuron         |
    |                               could not be found.                  |
    |             NO_MORE_NEURONS - if out of memory .                   |
    |                                                                    |
    +--------------------------------------------------------------------+
    |  SYNOPSIS : Attempts to find a suitable output neuron to activate  |
    |             that matches the input vector to the given vigilance   |
    |             level, and trains it to more closely match.            |
    +====================================================================+
    #endif

    short winning_neuron;
    boolean tried_new_neuron;

    tried_new_neuron = false;

    do {
        if (no_of_outputs != 0)
            {
                // find winning neuron

            if ((winning_neuron = activate(input_vector,
                                    vigilance_value)) != NO_MATCH_FOUND)
                        output_layer[winning_neuron]->train();

            }
        else
            winning_neuron = NO_MATCH_FOUND;

            // if no match found then try new neuron

        if (winning_neuron == NO_MATCH_FOUND)
            {
            if (tried_new_neuron)
                winning_neuron = NO_WINNER_FOUND;
            else
                {
                    // create new neuron

                if (new_output_neuron() == NO_MORE_NEURONS)
                    winning_neuron = NO_MORE_NEURONS;

                tried_new_neuron = true;
                }
            }

        } while (winning_neuron == NO_MATCH_FOUND);

    return (winning_neuron);
    }
// --------------------------------------------------------------------------

short ART_Network::activate(double input_vector[], double vigilance_value = 1.0)
    {
    #if 0
    +===============================================================+
    |  NAME : activate                                              |
    +---------------------------------------------------------------+
    |  PARAMETERS : input vector and vigilance level to match       |
    +---------------------------------------------------------------+
    |  RETURNS : number of winning neuron from zero up, or ...      |
    |                                                               |
    |             NO_MATCH_FOUND - if a suitable winning neuron     |
    |                              could not be found.              |
    |                                                               |
    +---------------------------------------------------------------+
    |  SYNOPSIS : activates networks and returns number of winning  |
    |             neuron                                            |
    +===============================================================+
    #endif

    short i, winning_neuron;
    double stimulus, n, d;
    boolean search;

    if (no_of_outputs != 0)
        {
            // clear outputs

        gain_1 = 1.0;
        gain_2 = 0.0;

        for (i = 0 ; i < no_of_outputs ; i++)
            output_layer[i]->activate();

            // activate net

        gain_2 = 1.0;

        for (i = 0 ; i < no_of_input_components ; i++)
            input_layer[i].set_stimulus(input_vector[i]);

        for (i = 0 ; i < no_of_input_components ; i++)
            input_layer[i].activate();

        search = true;

        do {    // find neuron with greatest stimulus

            stimulus = 0.0;
            winning_neuron = NO_MATCH_FOUND;

            for (i = 0 ; i < no_of_outputs ; i++)
                {
                n = output_layer[i]->get_stimulus();

                if (n > stimulus)
                    {
                    winning_neuron = i;
                    stimulus = n;
                    }
                }

                // check vigilance of winning neuron

            if (winning_neuron != NO_MATCH_FOUND)
                {
                output_layer[winning_neuron]->activate();
                gain_1 = 0.0;
                n = d = 0.0;

                for (i = 0 ; i < no_of_input_components ; i++)
                    {
                    input_layer[i].activate();
                    n += input_layer[i].get_activation();
                    d += input_vector[i];
                    }

                if (n/d >= vigilance_factor)
                    search = false;
                else
                    output_layer[winning_neuron]->reset();
                }

            } while (search && winning_neuron != NO_MATCH_FOUND);
        }

    return (winning_neuron);
    }
// --------------------------------------------------------------------------

short ART_Network::new_output_neuron(void)
    {
    #if 0
    +===================================================================+
    |  NAME : new_output_neuron                                         |
    +-------------------------------------------------------------------+
    |  PARAMETERS : none                                                |
    +-------------------------------------------------------------------+
    |  RETURNS : number of new neuron from zero up, or ...              |
    |                                                                   |
    |             NO_MORE_NEURONS - if out of memory .                  |
    |                                                                   |
    +-------------------------------------------------------------------+
    |  SYNOPSIS : creates new output neuron and links it to the inputs  |
    +===================================================================+
    #endif

    ARTR_Neuron **ptr, *new_output;
    short i, ret = NO_MORE_NEURONS;

        // create new neuron and link to input layer

    if ((new_output = new ARTR_Neuron) != NULL &&
        (ptr = (ARTR_Neuron **)realloc(output_layer, (no_of_outputs + 1) *
                                    sizeof(ARTR_Neuron *))) != NULL)
        {
        for (i = 0 ; i < no_of_input_components ; i++)
            input_layer[i] <= *new_output;

        output_layer = ptr;
        output_layer[no_of_outputs] = new_output;

        ret = ++no_of_outputs;
        }

    return (ret);
    }
// --------------------------------------------------------------------------

ostream& operator << (ostream& os, ART_Network& net)
    {
    #if 0
    +======================================================+
    |  NAME : operator <<                                  |
    +------------------------------------------------------+
    |  PARAMETERS : ostream & network referance            |
    +------------------------------------------------------+
    |  RETURNS : ostream referance                         |
    +------------------------------------------------------+
    |  SYNOPSIS : Save all weights for network to ostream  |
    +======================================================+
    #endif

    short i;

    for (i = 0 ; i < net.no_of_outputs ; i++)
        {
        os << *(net.output_layer[i]);
        }

    return (os);
    }
// --------------------------------------------------------------------------

istream& operator >> (istream& is, ART_Network& net)
    {
    #if 0
    +=================================================================+
    |                                                                 |
    +-----------------------------------------------------------------+
    |  NAME : operator >>                                             |
    +-----------------------------------------------------------------+
    |  PARAMETERS : istream & network referance                       |
    +-----------------------------------------------------------------+
    |  RETURNS : istream referance                                    |
    +-----------------------------------------------------------------+
    |  SYNOPSIS : loads weights previously output by the << operator  |
    +=================================================================+
    #endif

    short i;

    for (i = 0 ; i < net.no_of_outputs ; i++)
        is >> *(net.output_layer[i]);

    return (is);
    }
// -------------------------- END OF FILE ----------------------------------
