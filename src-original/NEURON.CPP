/********************* Simple neuron base class methods *************************/

#include <stdlib.h>
#include <stream.h>
#include "neuron.h"

// --------------------------------------------------------------------------

void_synapse *Neuron::link_new_dendrite(void_synapse *synapse)
    {
    #if 0
    +===================================================================+
    |  NAME : link_new_dendtite                                         |
    +-------------------------------------------------------------------+
    |  PARAMETERS : synapse pointer to be added                         |
    +-------------------------------------------------------------------+
    |  RETURNS : NULL if failed or the synapse pointer                  |
    +-------------------------------------------------------------------+
    |  SYNOPSIS : links a new dendtite pointing to the synapse that is  |
    |             pointed to by 'synapse'.                              |
    +===================================================================+
    #endif

    void_synapse *ptr;

        // realloc dendrite synapse ptr array to add new synapse ptr

    ptr = realloc(dendrite, (no_of_dendrites + 1) * sizeof(synapse));

    if (ptr != NULL)    // test if realloc successful
        {
        dendrite = ptr;                                 // assign new block to dendrite
        dendrite[no_of_dendrites] = synapse;            // add new synapse pointer
        no_of_dendrites++;                              // inc no of dendrites
        ptr = synapse;                                  // set return val to synapse
        }

    return ptr;
    }
// --------------------------------------------------------------------------

void_synapse *Neuron::link_new_synapse(Neuron *link, void_synapse *synapse)
    {
    #if 0
    +=====================================================================+
    |  NAME : link_new_synapse                                            |
    +---------------------------------------------------------------------+
    |  PARAMETERS : pointer to neuron to link to                          |
    |               pointer to synapse to link in                         |
    +---------------------------------------------------------------------+
    |  RETURNS : pointer to new synapse                                   |
    +---------------------------------------------------------------------+
    |  SYNOPSIS : links a new synapse into 'this' neurons axon and then   |
    |             connects a dendrite from the 'link' neuron to the new   |
    |             synapse.                                                |
    |                                                                     |
    |             This function is declared as virtual in the class       |
    |             definition so that derived classes can have there own   |
    |             version that creates its own synapse and then passes    |
    |             a pointer to it to this the parent class version, that  |
    |             will then link the newly created synapse in.            |
    +=====================================================================+
    #endif

    void_synapse *ptr;

    if (synapse == NULL)                                    // test for void synapse
        neural_error(FATAL, VOID_SYNAPSE, 10);

        // realloc axon synapse ptr array to add new synapse ptr

    ptr = realloc(axon_synapse, (no_of_axon_synapses + 1) * sizeof(synapse));

    if (ptr != NULL)    // test if realloc successful
        {
        axon_synapse = ptr;                                 // assign new block to axon
        axon_synapse[no_of_axon_synapses] = synapse;        // add new synapse pointer
        no_of_axon_synapses++;                              // inc no of axon synapses
        ptr = link->link_new_dendrite(synapse);             // create 'link' dendrite
        }

    return ptr;
    }
// --------------------------------------------------------------------------

Neuron::Neuron(void)
    {
    #if 0
    +===============================================================+
    |  NAME : Neuron                                                |
    +---------------------------------------------------------------+
    |  PARAMETERS : none                                            |
    +---------------------------------------------------------------+
    |  RETURNS : nothing                                            |
    +---------------------------------------------------------------+
    |  SYNOPSIS : Neuron class constucter, sets up default values.  |
    +===============================================================+
    #endif

    no_of_dendrites = 0;
    no_of_axon_synapses = 0;
    axon_synapse = NULL;
    dendrite = NULL;
    }
// --------------------------------------------------------------------------

Neuron::~Neuron(void)
    {
    #if 0
    +================================================================+
    |  NAME : ~Neuron                                                |
    +----------------------------------------------------------------+
    |  PARAMETERS : none                                             |
    +----------------------------------------------------------------+
    |  RETURNS : nothing                                             |
    +----------------------------------------------------------------+
    |  SYNOPSIS : Neuron class destructer, frees of any memory used  |
    +================================================================+
    #endif

    short i;

        // free off all axon synapses

    for (i = 0 ; i < no_of_axon_synapses ; i++)
        delete (axon_synapse[i]);

    if (axon_synapse)
        free(axon_synapse);

    if (dendrite)
        free(dendrite);
    }
// --------------------------------------------------------------------------

Neuron& Neuron::operator <= (Neuron &higher_level_neuron)
    {
    #if 0
    +===============================================================+
    |  NAME : operator <=                                           |
    +---------------------------------------------------------------+
    |  PARAMETERS : Neuron reference to link to                     |
    +---------------------------------------------------------------+
    |  RETURNS : reference to neuron linked to                      |
    +---------------------------------------------------------------+
    |  SYNOPSIS : Links 'this' neuron to the 'higher_level_neuron'  |
    +===============================================================+
    #endif

        // create new synapse between 'this' and the higher level neuron
        // fatal error if out of memory !

    if (link_new_synapse(&higher_level_neuron, NULL) == NULL)
        neural_error(FATAL, OUT_OF_MEMORY, 20);

    return(higher_level_neuron);
    }
// --------------------------------------------------------------------------

void neural_error(boolean recover, short errorcode, short position)
    {
    #if 0
    +====================================================================+
    |  NAME : neural_error                                               |
    +--------------------------------------------------------------------+
    |  PARAMETERS : boolean to say if error is recoverable               |
    |               code of error found                                  |
    |               position of error in source code                     |
    |                                                                    |
    +--------------------------------------------------------------------+
    |  RETURNS : nothing                                                 |
    +--------------------------------------------------------------------+
    |  SYNOPSIS : this function displays text for error code passed and  |
    |             exits if not recoverable.                              |
    +====================================================================+
    #endif

    cout << "\nNEURAL ERROR : ";

    switch (errorcode)                                      // display text for error code
        {
        case OUT_OF_MEMORY:
            cout << "Out of memory";
            break;
        case VOID_SYNAPSE:
            cout << "Void synapse";
            break;
        }
    cout << ", position " << position;                      // and position

    if (!recover)                                           // if not recoverable exit
        exit(1);
    }
// -------------------------- END OF FILE ----------------------------------
