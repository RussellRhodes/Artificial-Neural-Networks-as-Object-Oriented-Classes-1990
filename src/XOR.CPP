/***************** XOR PROBLEM - BACK PROPAGATION IMPLEMENTATION ****************/

#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <ctime>
#include <fstream>
#include "BP.H"
#include "console.h"

    // global variables

const char *title = "XOR Back Propagation Neural Network, Version 1.00";

double error_tolerance = 1;
long training_iterations = 0;
time_t training_time = 0;

double training_set[4][3] =     {{0.0, 0.0, 0.0},
                                 {0.0, 1.0, 1.0},
                                 {1.0, 0.0, 1.0},
                                 {1.0, 1.0, 0.0}};

BP_Neuron input_A, input_B, hidden_1, hidden_2, output_C;

    // function prototypes

void    centre_display(short row, const char *string);
void    display_training_data(short start_row);
void    train_net(void);
void    run_net(void);
void    save_parameters(void);
boolean load_parameters(const char *name);
boolean test_for_escape(void);
// --------------------------------------------------------------------------

int main(int argc, char *argv[])
    {
    #if 0
    +=======================================================================+
    |  NAME : main                                                          |
    +-----------------------------------------------------------------------+
    |  PARAMETERS : argc, argv                                              |
    +-----------------------------------------------------------------------+
    |  RETURNS : error level                                                |
    +-----------------------------------------------------------------------+
    |  SYNOPSIS : links all neurons together, loads weights in if required  |
    |             and provides front end menu.                              |
    |                                                                       |
    +=======================================================================+
    #endif

    boolean finished = false;

    console_init();

        // link all neurons together

    input_A <= hidden_1 <= output_C;
    input_B <= hidden_1;
    input_A <= hidden_2;
    input_B <= hidden_2 <= output_C;

    if (argc == 2)                                          // any command arguments ?
        {
            // load in weights

        if (!load_parameters(argv[1]))
            {
            cout << "Error loading file '" << argv[1] << "'.";
            exit (1);
            }
        }
    else
        {
            // get network parameters

        cls();
        centre_display(1, title);

        cout << "\n\nNew Network !\n";

        cout << "Enter new learning rate (e.g. 0.1)     : ";
        cin >> learning_rate;

        cout << "Enter new momentum constant (e.g. 0.9) : ";
        cin >> momentum_constant;
        }

    while (!finished)
        {   // main menu

        char c;

        cls();
        centre_display(1, title);
        display_training_data(8);
        centre_display(24, "<S>ave  <T>rain  <R>un  <Q>uit  ?");

        c = read_key_echo();

        switch (c)
            {
            case 't':
            case 'T':
                train_net();
                break;
            case 'r':
            case 'R':
                run_net();
                break;
            case 's':
            case 'S':
                save_parameters();
                break;
            case 'q':
            case 'Q':
                finished = true;
                break;
            }
        }

    cls();
    exit (0);
    }
// --------------------------------------------------------------------------

void centre_display(short row, const char *string)
    {
    #if 0
    +========================================================+
    |  NAME : centre_display                                 |
    +--------------------------------------------------------+
    |  PARAMETERS : row to display at and string to display  |
    +--------------------------------------------------------+
    |  RETURNS : nothing                                     |
    +--------------------------------------------------------+
    |  SYNOPSIS : displays string in centre of row.          |
    +========================================================+
    #endif

    move_to(row, (80 - (int)strlen(string)) / 2);
    cout << string;
    }
// --------------------------------------------------------------------------

void display_training_data(short start_row)
    {
    #if 0
    +======================================================================+
    |  NAME : display_training_data                                        |
    +----------------------------------------------------------------------+
    |  PARAMETERS : row to display at                                      |
    +----------------------------------------------------------------------+
    |  RETURNS : nothing                                                   |
    +----------------------------------------------------------------------+
    |  SYNOPSIS : displays all training parameters starting at start row.  |
    +======================================================================+
    #endif

    char buffer[80];
    short hours, minutes, seconds;
    long rate = 0;

        // convert training time to hours : mins : secs

    hours = training_time / 3600L;
    minutes = (training_time - (hours * 3600L)) / 60L;
    seconds = training_time - (hours * 3600L) - (minutes * 60L);

        // calc training rate -
        //          iterations * no in training set * no of connections in net

    if (training_time > 0)
        rate = (training_iterations * 4 * 6) / training_time;

        // display all parameters

    centre_display(start_row, "Current Network Parameters");
    start_row += 2;

    sprintf(buffer, "Learning rate - %.1f", learning_rate);
    centre_display(start_row++, buffer);

    sprintf(buffer, "Momentum constant - %.1f", momentum_constant);
    centre_display(start_row++, buffer);

    if (training_iterations > 0)
        {
        sprintf(buffer, "Actual error tolerance - %.2f" , error_tolerance);
        centre_display(start_row++, buffer);

        sprintf(buffer, "Training iterations - %ld", training_iterations);
        centre_display(start_row++, buffer);

        sprintf(buffer, "Training time - %d hours, %d minutes and %d seconds",
                hours, minutes, seconds);
        centre_display(start_row++, buffer);

        if (training_time > 0)
            {
            sprintf(buffer, "Training rate - %d interconections per second", (int)rate);
            centre_display(start_row++, buffer);
            }
        }
    }
// --------------------------------------------------------------------------

void train_net(void)
    {
    #if 0
    +====================================================================+
    |  NAME : train_net                                                  |
    +--------------------------------------------------------------------+
    |  PARAMETERS : none                                                 |
    +--------------------------------------------------------------------+
    |  RETURNS : nothing                                                 |
    +--------------------------------------------------------------------+
    |  SYNOPSIS : trains network with training set until required error  |
    |             tolerance is reached.                                  |
    |                                                                    |
    +====================================================================+
    #endif

    long iterations = 0L;
    time_t start_time, end_time;
    double actual_error;
    boolean finished = false, abort = false;

    cls();
    centre_display(1, title);
    centre_display(3, "Train Network");

        // get required error tolerance

    move_to(6, 1);
    cout << "Enter error tolerance target (e.g. 0.0001) : ";
    cin >> error_tolerance;

    cout << "\nTraining, please wait...\n";

        // remember start time

    time(&start_time);

    do  {
        short set_no;
        double error;

        actual_error = 0;
        finished = true;

            // train all four training sets

        for (set_no = 0 ; set_no < 4 ; set_no++)
            {
                // set inputs and activate bottom up

            input_A.set_stimulus(training_set[set_no][0]);
            input_B.set_stimulus(training_set[set_no][1]);

            input_A.activate();
            input_B.activate();
            hidden_1.activate();
            hidden_2.activate();
            output_C.activate();

                // calc error value

            error = fabs(training_set[set_no][2] - output_C.get_activation());
            if (error > actual_error)
                actual_error = error;

                // if greater than required train top down

            if (error > error_tolerance)
                {
                output_C.train(training_set[set_no][2]);
                hidden_1.train();
                hidden_2.train();
                finished = false;                           // trained so not finished
                }
            }

            // test for user abort

        abort = test_for_escape();

        iterations++;
        } while (!finished && !abort);

        // get training end time

    time(&end_time);

        // add in to training parameters

    training_time += end_time - start_time;
    training_iterations += iterations;
    error_tolerance = actual_error;

    if (!abort)
        {
        while (!_kbhit())
            {
            time (&start_time);

            if (start_time & 1L)
                {
                centre_display(23, "\aTRAINING COMPLETE\n");

                do  {
                    time(&end_time);
                    } while (end_time & 1L);

                centre_display(23, "                 \n");
                }
            }

        read_key();
        }
    }
// --------------------------------------------------------------------------

void run_net(void)
    {
    #if 0
    +=======================================================================+
    |  NAME : run_net                                                       |
    +-----------------------------------------------------------------------+
    |  PARAMETERS : none                                                    |
    +-----------------------------------------------------------------------+
    |  RETURNS : none                                                       |
    +-----------------------------------------------------------------------+
    |  SYNOPSIS : runs the network, lets the user enter values for the two  |
    |             inputs and displays the output.                           |
    +=======================================================================+
    #endif

    #define GATE_ROW    7

    boolean finished = false;

    do  {
        double A,B,C;
        char c;

            // display title and XOR gate

        cls();
        centre_display(1, title);
        centre_display(3, "Run Network");

        move_to(GATE_ROW, 34);
        cout << "┌────────┐";
        move_to(GATE_ROW + 1, 34);
        cout << "│        │";
        move_to(GATE_ROW + 2, 23);
        cout << "A ─────────┤        │";
        move_to(GATE_ROW + 3, 34);
        cout << "│  XOR   ├───────── C";
        move_to(GATE_ROW + 4, 23);
        cout << "B ─────────┤        │";
        move_to(GATE_ROW + 5, 34);
        cout << "│        │";
        move_to(GATE_ROW + 6, 34);
        cout << "└────────┘";

            // get input values and display on gate

        move_to(GATE_ROW + 10, 1);
        cout << "Enter value for XOR gate input A : ";
        cin >> A;

        move_to(GATE_ROW + 2, 11);
        cout << form("%10.2f", A);

        move_to(GATE_ROW + 11, 1);
        cout << "Enter value for XOR gate input B : ";
        cin >> B;

        move_to(GATE_ROW + 4, 11);
        cout << form("%10.2f", B);

            // set input stimuli and activate network

        input_A.set_stimulus(A);
        input_B.set_stimulus(B);

        input_A.activate();
        input_B.activate();
        hidden_1.activate();
        hidden_2.activate();
        C = output_C.activate();

            // display output on gate

        move_to(GATE_ROW + 3, 57);
        cout << form("%-10.2f", C);

            // quit or continue ?

        centre_display(24, "<Q>uit or any other key to continue : ");
        c = read_key_echo();
        finished = (c == 'q' || c == 'Q');
        } while (!finished);
    }
// --------------------------------------------------------------------------

void save_parameters(void)
    {
    #if 0
    +=======================================================================+
    |  NAME : save_parameters                                               |
    +-----------------------------------------------------------------------+
    |  PARAMETERS : none                                                    |
    +-----------------------------------------------------------------------+
    |  RETURNS : none                                                       |
    +-----------------------------------------------------------------------+
    |  SYNOPSIS : saves all training parameters and neuron weights to file  |
    +=======================================================================+
    #endif

    char c, fname[80];

    cls();
    centre_display(1, title);
    centre_display(3, "Save Parameters");

        // get file name

    move_to(6, 1);
    cout << "Enter file name to save to : ";
    cin >> fname;

        // create file object

    std::ofstream parmfile(fname);

        // output all values to file ostream

    if (parmfile.good())
        parmfile << "Learning rate : " << learning_rate << "\n";

    if (parmfile.good())
        parmfile << "Momentum constant : " << momentum_constant << "\n";

    if (parmfile.good())
        parmfile << "Training iterations : " << training_iterations << "\n";

    if (parmfile.good() && training_iterations > 0)
        {
        parmfile << "Actual error tolerance : " << error_tolerance << "\n";

        if (parmfile.good())
            parmfile << "Training time : " << training_time << "\n";

        if (parmfile.good())
            parmfile << output_C;

        if (parmfile.good())
            parmfile << hidden_1;

        if (parmfile.good())
            parmfile << hidden_2;

        if (parmfile.good())
            parmfile << input_A;

        if (parmfile.good())
            parmfile << input_B;

        }

    if (parmfile.fail())                                 // has there been an error
        {
        cout << "\a";
        centre_display(24, "Error saving file, hit any key to continue ");
        c = read_key_echo();
        }
    }
// --------------------------------------------------------------------------

boolean load_parameters(const char *fname)
    {
    #if 0
    +======================================================================+
    |  NAME : load_parameters                                              |
    +----------------------------------------------------------------------+
    |  PARAMETERS : filename                                               |
    +----------------------------------------------------------------------+
    |  RETURNS : true if loaded ok                                         |
    +----------------------------------------------------------------------+
    |  SYNOPSIS : loads all network parameters and weights from filename.  |
    +======================================================================+
    #endif

    short i;

        // create file object

    std::ifstream parmfile(fname);

        // input all values from file istream

    for (i = 0 ;
         i <= (training_iterations > 0 ? 4 : 2) && parmfile.good() ;
         i++)
        {
        parmfile.ignore(80, ':');                   // skip to ':'

        switch (i)
            {
            case 0:
                parmfile >> learning_rate;
                break;
            case 1:
                parmfile >> momentum_constant;
                break;
            case 2:
                parmfile >> training_iterations;
                break;
            case 3:
                parmfile >> error_tolerance;
                break;
            case 4:
                parmfile >> training_time;
                break;

            }
        parmfile.ignore(80, '\n');                       // skip to '\n'
        }

        // and neuron weights as well

    if (parmfile.good() && training_iterations > 0)
        {
        if (parmfile.good())
            parmfile >> output_C;

        if (parmfile.good())
            parmfile >> hidden_1;

        if (parmfile.good())
            parmfile >> hidden_2;

        if (parmfile.good())
            parmfile >> input_A;

        if (parmfile.good())
            parmfile >> input_B;

        }

        // return true if not failed

    return (!parmfile.fail());
    }
// --------------------------------------------------------------------------

boolean test_for_escape(void)
    {
    #if 0
    +===================================================================+
    |  NAME : test_for_escape                                           |
    +-------------------------------------------------------------------+
    |  PARAMETERS : none                                                |
    +-------------------------------------------------------------------+
    |  RETURNS : true if escape pressed                                 |
    +-------------------------------------------------------------------+
    |  SYNOPSIS : tests to see if ESC key has been pressed and returns  |
    |             true if so.                                           |
    |                                                                   |
    +===================================================================+
    #endif

    return (_kbhit() && read_key() == 27);
    }
//-------------------------- END OF FILE ----------------------------------
