/******************* Back Propagation Pattern Recognition *******************/

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include "BP.H"
#include "console.h"

#define MAX_NAME            8                   // DOS style file name limits
#define MAX_EXT             3

    // key definitions

#define END         0x4F00
#define HOME        0x4700
#define BSP         0x08
#define DEL         0x5300
#define INS         0x5200
#define ESC         0x1B
#define ENT         0x0D
#define CRUP        0x4800
#define CRDN        0x5000
#define CRLEFT      0x4B00
#define CRRIGHT     0x4D00
#define PGUP        0x4900
#define PGDN        0x5100
#define F1          0x3B00
#define F2          0x3C00
#define F3          0x3D00
#define F4          0x3E00
#define F5          0x3F00
#define F6          0x4000
#define F7          0x4100
#define F8          0x4200
#define F9          0x4300
#define F10         0x4400
#define SPACE       0x0020

#define MAX_COLS            64
#define MAX_ROWS            8

#define GRID_ROW            6
#define OUTPUT_ROW          (GRID_ROW + rows_in_pattern + 3)

#define HIDDEN_NEURONS      10
#define MAX_OUTPUTS         26                  // one letter per catagory
#define MAX_ITERATIONS      100000L
#define LEARNING_RATE       0.1                 // higher momentum than this
#define MOMENTUM            0.5                 // stops the net converging

    // Three layer back propagation network

struct BP_Network
    {
    unsigned int no_of_inputs, no_of_outputs;
    BP_Neuron *input, *hidden, *output;

    BP_Network(unsigned int inputs, unsigned int outputs);
    ~BP_Network(void);
    short activate(double pattern[]);           // returns strongest output
    void train(double pattern[], unsigned int target);
    };

    // global variables

const char *title_string = "Back Propagation Neural Network";
const char *sub_title_string = "Pattern Recognition - Version 1.00x";
const char *menu = "<S>ave <T>rain <R>un <Q>uit ?";

BP_Network *net = NULL;                         // NULL until trained or loaded

char net_name[MAX_NAME + 1];

unsigned int cols_in_pattern;
unsigned int rows_in_pattern;
unsigned int no_in_pattern;

    // function prototypes

boolean load_net(const char *name);
void load_weights(void);
void display_parameters(unsigned short row);
void train_net(void);
void run_net(void);
void save_net(void);
void draw_grid(unsigned short row, double pattern[]);
void draw_outputs(unsigned short row, short no_of_outputs, short winner);
void centre_display(short row, const char *string);
unsigned short getkey(void);
void screen_header(const char *heading);
void error_message(const char *message);
// --------------------------------------------------------------------------

BP_Network::BP_Network(unsigned int inputs, unsigned int outputs)
    {
#if 0
    +----------------------------------------------------------+
    |  NAME : BP_Network                                      |
    |  SYNOPSIS : Creates the layers and fully links them     |
    +----------------------------------------------------------+
    #endif

    unsigned int i, h, o;

    no_of_inputs = inputs;
    no_of_outputs = outputs;

    input = new BP_Neuron[inputs];
    hidden = new BP_Neuron[HIDDEN_NEURONS];
    output = new BP_Neuron[outputs];

    for (i = 0 ; i < inputs ; i++)
        for (h = 0 ; h < HIDDEN_NEURONS ; h++)
            input[i] <= hidden[h];

    for (h = 0 ; h < HIDDEN_NEURONS ; h++)
        for (o = 0 ; o < outputs ; o++)
            hidden[h] <= output[o];
    }
// --------------------------------------------------------------------------

BP_Network::~BP_Network(void)
    {
    delete [] input;
    delete [] hidden;
    delete [] output;
    }
// --------------------------------------------------------------------------

short BP_Network::activate(double pattern[])
    {
#if 0
    +----------------------------------------------------------+
    |  NAME : activate                                        |
    |  SYNOPSIS : Feeds a pattern forward through the net     |
    +----------------------------------------------------------+
    #endif

    unsigned int i;
    short winner = 0;

    for (i = 0 ; i < no_of_inputs ; i++)
        {
        input[i].set_stimulus(pattern[i]);
        input[i].activate();
        }

    for (i = 0 ; i < HIDDEN_NEURONS ; i++)
        hidden[i].activate();

    for (i = 0 ; i < no_of_outputs ; i++)
        {
        output[i].activate();

        if (output[i].get_activation() > output[winner].get_activation())
            winner = i;
        }

    return (winner);
    }
// --------------------------------------------------------------------------

void BP_Network::train(double pattern[], unsigned int target)
    {
#if 0
    +----------------------------------------------------------+
    |  NAME : train                                           |
    |  SYNOPSIS : One back propagation step for one pattern   |
    +----------------------------------------------------------+
    #endif

    unsigned int i;

    activate(pattern);

        // output layer first, hidden layer uses its delta values

    for (i = 0 ; i < no_of_outputs ; i++)
        output[i].train(i == target ? 1.0 : 0.0);

    for (i = 0 ; i < HIDDEN_NEURONS ; i++)
        hidden[i].train();
    }
// --------------------------------------------------------------------------

int main(int argc, char *argv[])
    {
    int c;

    console_init();
    cursor_block();

    if (argc != 2)
        {
        cout << "Usage : pr_bp <network name>    (e.g. pr_bp NUMBERS)\n";
        exit (1);
        }

    if (!load_net(argv[1]))
        {
        cout << "Error loading DEFinition file : \"" << argv[1] << "\"\n";
        exit (1);
        }

    load_weights();

        // main menu

    do {
        screen_header("");
        display_parameters(10);
        centre_display(24, menu);

        c = read_key_echo();

        switch(c)
            {
            case 's':
            case 'S':
                if (net)
                    save_net();
                else
                    cout << "\a";
                break;

            case 't':
            case 'T':
                train_net();
                break;

            case 'r':
            case 'R':
                if (net)
                    run_net();
                else
                    cout << "\a";
                break;
            }

        } while (c != 'q' && c != 'Q');

    delete net;
    cls();
    }
// --------------------------------------------------------------------------

void screen_header(const char *heading)
    {
    cls();
    centre_display(1, title_string);
    centre_display(2, sub_title_string);
    centre_display(4, heading);
    }
// --------------------------------------------------------------------------

void error_message(const char *message)
    {
    cout << "\a";
    centre_display(24, message);
    read_key();
    }
// --------------------------------------------------------------------------

void display_parameters(unsigned short row)
    {
    centre_display(row, "Network Parameters");
    row += 2;

    centre_display(row++, form("Name : %s", net_name));
    centre_display(row++, form("Number in input pattern : %u", no_in_pattern));
    centre_display(row++, form("Number of hidden neurons : %d", HIDDEN_NEURONS));
    centre_display(row++, form("Current number of output catagories : %u",
                                        net ? net->no_of_outputs : 0));
    }
// --------------------------------------------------------------------------

boolean load_net(const char *name)
    {
#if 0
    +----------------------------------------------------------+
    |  NAME : load_net                                        |
    |  SYNOPSIS : Reads the pattern size from the DEF file    |
    +----------------------------------------------------------+
    #endif

    boolean ok;
    FILE *fp;

    if (strlen(name) > MAX_NAME)
        return (false);

    strcpy(net_name, name);
    for (char *p = net_name ; *p ; p++)
        *p = (char)toupper((unsigned char)*p);

    if ((fp = fopen(form("%s.DEF", name), "r")) == NULL)
        return (false);

    ok = fscanf(fp, "NUMBER OF COLUMNS = %u\n", &cols_in_pattern) == 1 &&
         cols_in_pattern <= MAX_COLS &&
         fscanf(fp, "NUMBER OF ROWS = %u\n", &rows_in_pattern) == 1 &&
         rows_in_pattern <= MAX_ROWS;

    fclose(fp);

    no_in_pattern = cols_in_pattern * rows_in_pattern;

    return (ok);
    }
// --------------------------------------------------------------------------

void load_weights(void)
    {
#if 0
    +----------------------------------------------------------+
    |  NAME : load_weights                                    |
    |  SYNOPSIS : Loads saved weights from BPW file if any    |
    +----------------------------------------------------------+
    #endif

    unsigned int hidden = 0, outputs = 0, i;
    std::ifstream parmfile(form("%s.BPW", net_name));

    if (!parmfile.good())
        return;                                 // nothing saved yet

    parmfile >> hidden >> outputs;
    parmfile.ignore(80, '\n');

    if (parmfile.good() && hidden == HIDDEN_NEURONS &&
                            outputs > 0 && outputs <= MAX_OUTPUTS)
        {
        net = new BP_Network(no_in_pattern, outputs);

        for (i = 0 ; i < outputs ; i++)
            parmfile >> net->output[i];

        for (i = 0 ; i < HIDDEN_NEURONS ; i++)
            parmfile >> net->hidden[i];

        for (i = 0 ; i < no_in_pattern ; i++)
            parmfile >> net->input[i];
        }

    if (net == NULL || parmfile.fail())
        {
        delete net;
        net = NULL;

        screen_header("LOAD WEIGHTS");
        error_message("Error loading BPW file, hit any key to continue ");
        }
    }
// --------------------------------------------------------------------------

void save_net(void)
    {
#if 0
    +----------------------------------------------------------+
    |  NAME : save_net                                        |
    |  SYNOPSIS : Saves network weights to BPW file           |
    +----------------------------------------------------------+
    #endif

    unsigned int i;
    std::ofstream parmfile(form("%s.BPW", net_name));

    parmfile.precision(17);
    parmfile << HIDDEN_NEURONS << " " << net->no_of_outputs << "\n";

    for (i = 0 ; i < net->no_of_outputs ; i++)
        parmfile << net->output[i];

    for (i = 0 ; i < HIDDEN_NEURONS ; i++)
        parmfile << net->hidden[i];

    for (i = 0 ; i < no_in_pattern ; i++)
        parmfile << net->input[i];

    parmfile.flush();

    if (parmfile.fail())
        {
        screen_header("SAVE WEIGHTS");
        error_message("Error saving BPW file, hit any key to continue ");
        }
    }
// --------------------------------------------------------------------------

void train_net(void)
    {
#if 0
    +----------------------------------------------------------+
    |  NAME : train_net                                       |
    |  SYNOPSIS : Trains on all DEF patterns to a tolerance   |
    +----------------------------------------------------------+
    #endif

    unsigned int no_of_patterns = 0, i, p, temp;
    double tolerance = 0.0, error, worst;
    long iteration = 0;
    boolean err, stopped = false;
    FILE *file;

    screen_header("TRAIN NETWORK");

        // read all patterns first, back propagation cycles through them

    if ((file = fopen(form("%s.DEF", net_name), "r")) == NULL)
        {
        error_message("Error loading DEF file, hit any key to continue ");
        return;
        }

    err = fscanf(file, "NUMBER OF COLUMNS = %*d\n") == EOF ||
          fscanf(file, "NUMBER OF ROWS = %*d\n") == EOF ||
          fscanf(file, "NUMBER OF PATTERNS = %u\n", &no_of_patterns) != 1 ||
          no_of_patterns == 0 || no_of_patterns > MAX_OUTPUTS;

    double *patterns = new double[err ? 1 : no_of_patterns * no_in_pattern];

    for (i = 0 ; !err && i < no_of_patterns * no_in_pattern ; i++)
        {
        if (fscanf(file, " %u ", &temp) != 1)
            err = true;
        else
            patterns[i] = temp ? 1.0 : 0.0;
        }

    fclose(file);

    if (err)
        {
        delete [] patterns;
        error_message("Error loading DEF file, hit any key to continue ");
        return;
        }

    move_to(22, 22);
    cout << "Enter error tolerance (e.g. 0.1) : ";

    if (!(cin >> tolerance) || tolerance <= 0.0 || tolerance >= 1.0)
        {
        cin.clear();
        cin.ignore(80, '\n');
        delete [] patterns;
        error_message("Tolerance must be between 0 and 1, hit any key ");
        return;
        }

    learning_rate = LEARNING_RATE;
    momentum_constant = MOMENTUM;

    delete net;                                 // always start afresh
    net = new BP_Network(no_in_pattern, no_of_patterns);

    centre_display(24, "Training, press <ESC> to stop");
    cout.flush();

    do {
        worst = 0.0;

        for (p = 0 ; p < no_of_patterns ; p++)
            {
            double *pattern = patterns + p * no_in_pattern;
            double pattern_error = 0.0;

            net->activate(pattern);

            for (i = 0 ; i < no_of_patterns ; i++)
                {
                error = fabs((i == p ? 1.0 : 0.0) -
                                        net->output[i].get_activation());
                if (error > pattern_error)
                    pattern_error = error;
                }

            if (pattern_error > tolerance)
                net->train(pattern, p);

            if (pattern_error > worst)
                worst = pattern_error;
            }

        iteration++;

        if (_kbhit() && read_key() == ESC)
            stopped = true;

        } while (worst > tolerance && !stopped && iteration < MAX_ITERATIONS);

    delete [] patterns;

    screen_header("TRAIN NETWORK");
    centre_display(10, worst <= tolerance ? "Training complete" :
                                        "Training did NOT reach tolerance");
    centre_display(12, form("Training iterations : %ld", iteration));
    centre_display(13, form("Largest output error : %g", worst));
    centre_display(24, "Hit any key to continue ");
    read_key();
    }
// --------------------------------------------------------------------------

void run_net(void)
    {
#if 0
    +----------------------------------------------------------+
    |  NAME : run_net                                         |
    |  SYNOPSIS : Lets user draw a pattern and recognises it  |
    +----------------------------------------------------------+
    #endif

    double *input_pattern = new double[no_in_pattern]();
    unsigned int r = 0, c = 0;
    int col = 40 - (int)(cols_in_pattern - cols_in_pattern / 2);
    unsigned short key;
    short winner;

    do {
        screen_header("RUN NETWORK");
        draw_grid(GRID_ROW, input_pattern);

        do {
            move_to(GRID_ROW + 2 + r, col + c);
            key = getkey();

            switch (key)
                {
                case SPACE:
                    input_pattern[r * cols_in_pattern + c] =
                        (input_pattern[r * cols_in_pattern + c] == 1.0) ?
                                                                0.0 : 1.0;
                    draw_grid(GRID_ROW, input_pattern);
                    break;

                case CRRIGHT:
                    if (c < cols_in_pattern - 1)
                        c++;
                    break;

                case CRLEFT:
                    if (c > 0)
                        c--;
                    break;

                case CRDN:
                    if (r < rows_in_pattern - 1)
                        r++;
                    break;

                case CRUP:
                    if (r > 0)
                        r--;
                    break;
                }

            } while (key != ENT);

            // mark the strongest output if it is more on than off

        winner = net->activate(input_pattern);
        double value = net->output[winner].get_activation();

        draw_outputs(OUTPUT_ROW, net->no_of_outputs, value > 0.5 ? winner : -1);

        centre_display(22, value > 0.5 ?
            form("Recognised %c, output value %.2f", 'A' + winner, value) :
            "Pattern not recognised");

        centre_display(24, "<Q>uit or any key to continue : ");
        key = getkey();
        } while (key != 'q' && key != 'Q');

    delete [] input_pattern;
    }
// --------------------------------------------------------------------------

void draw_grid(unsigned short row, double pattern[])
    {
    #if 0
    +=========================================+
    |  NAME : draw_grid                       |
    +-----------------------------------------+
    |  PARAMETERS : input pattern to display  |
    +-----------------------------------------+
    |  RETURNS : nothing                      |
    +-----------------------------------------+
    |  SYNOPSIS : displays pattern on a grid  |
    +=========================================+
    #endif

    unsigned int r, c, n;
    const char *title = "Input Pattern";
    std::string line;
    int col;

    n = 0;
    col = 40 - (int)(cols_in_pattern - cols_in_pattern / 2);
    row += 2;

        // display box

    line = "╔";
    for (c = 0 ; c < cols_in_pattern + 2 ; c++)
        line += "═";
    line += "╗";

    move_to(row - 1, col - 2);
    cout << line;

    line = "╚";
    for (c = 0 ; c < cols_in_pattern + 2 ; c++)
        line += "═";
    line += "╝";

    move_to(row + rows_in_pattern, col - 2);
    cout << line;

        // and pattern

    for (r = 0 ; r < rows_in_pattern ; r++)
        {
        line = "║ ";

        for (c = 0 ; c < cols_in_pattern ; c++)
            line += pattern[n++] ? "\x1b[48;5;238m \x1b[49m" : " ";    // dark grey cell

        line += " ║";

        move_to(row + r, col - 2);
        cout << line;
        }

        // and title

    move_to(row - 2, col + (int)(cols_in_pattern - cols_in_pattern / 2) -
                            (int)(strlen(title) - strlen(title) / 2));
    cout << title;
    }
// --------------------------------------------------------------------------

void draw_outputs(unsigned short row, short no_of_outputs, short winner)
    {
    #if 0
    +========================================================+
    |  NAME : draw_outputs                                   |
    +--------------------------------------------------------+
    |  PARAMETERS : number of outputs and winning neuron     |
    +--------------------------------------------------------+
    |  RETURNS : nothing                                     |
    +--------------------------------------------------------+
    |  SYNOPSIS : displays winning output in a block format  |
    +========================================================+
    #endif

    short c;
    const char *title = "Output Catagories";
    unsigned short col;

    col = no_of_outputs * 2;
    col = 40 - (col - col / 2);
    row += 2;

        // draw box

    move_to(row - 1, col - 2);
    cout << "┌─";
    move_to(row, col - 2);
    cout << "│";
    move_to(row + 1, col - 2);
    cout << "│";
    move_to(row + 2, col - 2);
    cout << "└─";

        // and winning output

    for (c = 0 ; c < no_of_outputs ; c++)
        {
        move_to(row - 1, col + c * 2);
        cout << "─";

        move_to(row, col + c * 2);
        cout << form ("%c", 'A' + c);

        move_to(row + 1, col + c * 2);
        cout << (c == winner ? "■" : " ");

        move_to(row + 2, col + c * 2);
        cout << "─";

        move_to(row - 1, col + c * 2 + 1);
        cout << "─";
        move_to(row, col + c * 2 + 1);
        cout << " ";
        move_to(row + 1, col + c * 2 + 1);
        cout << " ";
        move_to(row + 2, col + c * 2 + 1);
        cout << "─";
        }

    move_to(row - 1, col + no_of_outputs * 2);
    cout << "┐";
    move_to(row, col + no_of_outputs * 2);
    cout << "│";
    move_to(row + 1, col + no_of_outputs * 2);
    cout << "│";
    move_to(row + 2, col + no_of_outputs * 2);
    cout << "┘";

        // and title

    c = col + no_of_outputs - (int)(strlen(title) - strlen(title) / 2);
    move_to(row - 2, c);
    cout << title;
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

unsigned short getkey(void)
    {
    #if 0
    +============================+
    |  NAME : get_key            |
    +----------------------------+
    |  PARAMETERS : none         |
    +----------------------------+
    |  RETURNS : key pressed     |
    +----------------------------+
    |  SYNOPSIS : gets full key  |
    +============================+
    #endif

    unsigned short key;

    key = read_key();

    if (key == 0 || key == 0xE0)            // extended key (arrows etc.)
        key = read_key() << 8;

    return (key);
    }
// -------------------------- END OF FILE ----------------------------------
