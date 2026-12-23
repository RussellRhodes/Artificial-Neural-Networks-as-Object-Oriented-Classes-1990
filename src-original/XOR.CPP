/***************** XOR PROBLEM - BACK PROPAGATION IMPLEMENTATION ****************/

#include <stream.h>
#include <file.h>
#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include "bp.h"

    // define macros for ANSI screen routines

#define cls()           cout << "\x1b[2J\x1b[H"
#define move(row, col)  cout << form("\x1b[%d;%dH", row, col)
#define max(a, b)       a > b ? a : b

    // global variables

char *title = "XOR Back Propagation Neural Network, Version 1.00";

double error_tolerance = 1;
long training_iterations = 0;
time_t training_time = 0;

double training_set[4][3] =     {{0.0, 0.0, 0.0},
                                 {0.0, 1.0, 1.0},
                                 {1.0, 0.0, 1.0},
                                 {1.0, 1.0, 0.0}};

BP_Neuron input_A, input_B, hidden_1, hidden_2, output_C;

    // function prototypes

void    centre_display(short row, char *string);
void    display_training_data(short start_row);
void    train_net(void);
void    run_net(void);
void    save_parameters(void);
boolean load_parameters(char *name);
boolean test_for_escape(void);
// --------------------------------------------------------------------------

main(int argc, char *argv[])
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

        cout << "Enter new learning rate     : ";
        cin >> learning_rate;

        cout << "Enter new momentum constant : ";
        cin >> momentum_constant;
        }

    while (!finished)
        {   // main menu

        char c;

        cls();
        centre_display(1, title);
        display_training_data(8);
        centre_display(24, "<S>ave  <T>rain  <R>un  <Q>uit  ?");

        c = getche();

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

void centre_display(short row, char *string)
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

    move(row, (80 - strlen(string)) / 2);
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
    short hours, minutes, seconds, rate;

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

        sprintf(buffer, "Training iterations - %d", training_iterations);
        centre_display(start_row++, buffer);

        sprintf(buffer, "Training time - %d hours, %d minutes and %d seconds",
                hours, minutes, seconds);
        centre_display(start_row++, buffer);

        if (training_time > 0)
            sprintf(buffer, "Training rate - %d interconections per second", rate);
            centre_display(start_row++, buffer);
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

    register long iterations = 0L;
    time_t start_time, end_time;
    double actual_error;
    boolean finished = false, abort = false;

    cls();
    centre_display(1, title);
    centre_display(3, "Train Network");

        // get required error tolerance

    move(6, 1);
    cout << "Enter error tolerance target : ";
    cin >> error_tolerance;

    cout << "\nTraining, please wait...\n";

        // remember start time

    time(&start_time);

    do  {
        register short set_no;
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
            actual_error = max(actual_error, error);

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
        while (!kbhit())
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

        getch();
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

        move(GATE_ROW, 34);
        cout << "┌────────┐";
        move(GATE_ROW + 1, 34);
        cout << "│        │";
        move(GATE_ROW + 2, 23);
        cout << "A ─────────┤        │";
        move(GATE_ROW + 3, 34);
        cout << "│  XOR   ├───────── C";
        move(GATE_ROW + 4, 23);
        cout << "B ─────────┤        │";
        move(GATE_ROW + 5, 34);
        cout << "│        │";
        move(GATE_ROW + 6, 34);
        cout << "└────────┘";

            // get input values and display on gate

        move(GATE_ROW + 10, 1);
        cout << "Enter value for XOR gate input A : ";
        cin >> A;

        move(GATE_ROW + 2, 11);
        cout << form("%10.2f", A);

        move(GATE_ROW + 11, 1);
        cout << "Enter value for XOR gate input B : ";
        cin >> B;

        move(GATE_ROW + 4, 11);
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

        move(GATE_ROW + 3, 57);
        cout << form("%-10.2f", C);

            // quit or continue ?

        centre_display(24, "<Q>uit or any other key to continue : ");
        c = getche();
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

    move(6, 1);
    cout << "Enter file name to save to : ";
    cin >> fname;

        // create file object

    file parmfile(fname, output);

        // output all values to file ostream

    if (parmfile.os.good())
        parmfile.os << "Learning rate : " << learning_rate << "\r\n";

    if (parmfile.os.good())
        parmfile.os << "Momentum constant : " << momentum_constant << "\r\n";

    if (parmfile.os.good())
        parmfile.os << "Training iterations : " << training_iterations << "\r\n";

    if (parmfile.os.good() && training_iterations > 0)
        {
        parmfile.os << "Actual error tolerance : " << error_tolerance << "\r\n";

        if (parmfile.os.good())
            parmfile.os << "Training time : " << training_time << "\r\n";

        if (parmfile.os.good())
            parmfile.os << output_C;

        if (parmfile.os.good())
            parmfile.os << hidden_1;

        if (parmfile.os.good())
            parmfile.os << hidden_2;

        if (parmfile.os.good())
            parmfile.os << input_A;

        if (parmfile.os.good())
            parmfile.os << input_B;

        }

    if (parmfile.os.fail())                                 // has there been an error
        {
        cout << "\a";
        centre_display(24, "Error saving file, hit any key to continue ");
        c = getche();
        }
    }
// --------------------------------------------------------------------------

boolean load_parameters(char *fname)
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

    char c, buffer[80];
    short i;

        // create file object

    file parmfile(fname, input);

        // input all values from file istream

    for (i = 0 ;
         i <= (training_iterations > 0 ? 4 : 2) && parmfile.is.good() ;
         i++)
        {
        parmfile.is.get(buffer, 80, ':');                   // skip to ':'
        parmfile.is.get(c);                                 // and skip ':'

        switch (i)
            {
            case 0:
                parmfile.is >> learning_rate;
                break;
            case 1:
                parmfile.is >> momentum_constant;
                break;
            case 2:
                parmfile.is >> training_iterations;
                break;
            case 3:
                parmfile.is >> error_tolerance;
                break;
            case 4:
                parmfile.is >> training_time;
                break;

            }
        parmfile.is.get(buffer, 80);                        // skip to '\n'
        parmfile.is.get(c);                                 // and skip '\n'
        }

        // and neuron weights as well

    if (parmfile.is.good() && training_iterations > 0)
        {
        if (parmfile.is.good())
            parmfile.is >> output_C;

        if (parmfile.is.good())
            parmfile.is >> hidden_1;

        if (parmfile.is.good())
            parmfile.is >> hidden_2;

        if (parmfile.is.good())
            parmfile.is >> input_A;

        if (parmfile.is.good())
            parmfile.is >> input_B;

        }

        // return true if not failed

    return (!parmfile.is.fail());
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

    return (kbhit() && getch() == 27);
    }
//-------------------------- END OF FILE ----------------------------------
