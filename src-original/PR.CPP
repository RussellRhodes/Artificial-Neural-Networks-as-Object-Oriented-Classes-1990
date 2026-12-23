/********************* ART Net Pattern Recognition *********************/

#include <stream.h>
#include <math.h>
#include <stdlib.h>
#include <file.h>
#include <io.h>
#include "art_net.h"

    // definitions missing from Zortech

#define _MAX_FNAME          8
#define _MAX_EXT            3

    // define macros for ANSI screen routines

#define cls()               cout << "\x1b[2J\x1b[H"
#define move(row, col)      cout << form("\x1b[%d;%dH", row, col)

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

    // global variables

char *title_string = "Adaptive Resonance Theory Neural Network";
char *sub_title_string = "Pattern Recognition - Version 1.00x";
char *menu = "<S>ave <T>rain <R>un <Q>uit ?";

ART_Network &net;

char net_name[_MAX_FNAME + 1];

unsigned int cols_in_pattern;
unsigned int rows_in_pattern;
unsigned int no_in_pattern;

    // function prototypes

boolean load_net(char *name);
void display_parameters(unsigned short row);
void run_net(ART_Network &net);
boolean train_net(ART_Network &net);
void save_net(ART_Network &net);
void draw_grid(unsigned short row, double pattern[]);
void draw_outputs(unsigned short row, short no_of_outputs, short winner);
void centre_display(short row, char *string);
unsigned short getkey(void);
// --------------------------------------------------------------------------

int main(int argc, char *argv[])
    {
    #if 0
    +=====================================================================+
    |  NAME : main                                                        |
    +---------------------------------------------------------------------+
    |  PARAMETERS :                                                       |
    +---------------------------------------------------------------------+
    |  RETURNS : exit level                                               |
    +---------------------------------------------------------------------+
    |  SYNOPSIS : displays main menu, and lets the user choose an option  |
    +=====================================================================+
    #endif

    char c;

        // load network definition file

    if (!(argc == 2 && load_net(argv[1])))
        {
        cout << "Error loading DEFinition file : \"" << argv[1] << "\"\n";
        exit (1);
        }

        // main menu

    do {
        cls();
        centre_display(1, title_string);
        centre_display(2, sub_title_string);

        display_parameters(10);

        centre_display(24, menu);

        c = getche();

        switch(c)
            {
            case 's':
            case 'S':
                if (net.no_of_catagories() != 0)
                    save_net(net);
                else
                    cout << "\a";
                break;

            case 't':
            case 'T':
                if (!train_net(net))
                    {
                    c = 'Q';

                    cout <<
                        "Runtime Error : Out of memory creating network\n";

                    exit (2);
                    }

                break;
            case 'r':
            case 'R':
                if (net.no_of_catagories() != 0)
                    run_net(net);
                else
                    cout << "\a";

                break;
            }

        } while (c != 'q' && c != 'Q');

    cls();
    }
// --------------------------------------------------------------------------

void display_parameters(unsigned short row)
    {
    #if 0
    +==================================================+
    |  NAME : display_parameters                       |
    +--------------------------------------------------+
    |  PARAMETERS : none                               |
    +--------------------------------------------------+
    |  RETURNS : none                                  |
    +--------------------------------------------------+
    |  SYNOPSIS : displays current network parameters  |
    +==================================================+
    #endif

    char str[81];

    centre_display(row, "Network Parameters");
    row += 2;

    sprintf(str , "Name : %s", net_name);
    centre_display(row++, str);

    sprintf(str , "Number in input pattern : %d", no_in_pattern);
    centre_display(row++, str);

    sprintf(str , "Current number of output catagories : %d",
                                                    net.no_of_catagories());
    centre_display(row++, str);
    }
// --------------------------------------------------------------------------

boolean load_net(char *name)
    {
    #if 0
    +===================================================+
    |  NAME : load_net                                  |
    +---------------------------------------------------+
    |  PARAMETERS : name of network or NULL if none     |
    +---------------------------------------------------+
    |  RETURNS : true if loaded okay                    |
    +---------------------------------------------------+
    |  SYNOPSIS : loads and sets up network definition  |
    +---------------------------------------------------+
    |                                                   |
    +===================================================+
    #endif

    ART_Network *ptr;
    boolean ret = false, err = false;
    char fname[_MAX_FNAME + _MAX_EXT + 2];
    FILE *fp;

        // check file name is not too big

    if (strlen(name) > _MAX_FNAME)
        return (ret);

        // make DEF file name

    sprintf(fname, "%s.%s", name, "DEF");

        // open file and read in parameters

    if ((fp = fopen(fname, "r")) != NULL)
        {
        if ((fscanf(fp, "NUMBER OF COLUMNS = %d\n", &cols_in_pattern))
                                != 1 || cols_in_pattern > MAX_COLS)
            err = true;

        if (!err && ((fscanf(fp, "NUMBER OF ROWS = %d\n", &rows_in_pattern))
                                != 1 || rows_in_pattern > MAX_ROWS))
            err = true;

        fclose(fp);
        }

    if (!err)
        {
        char c, buffer[80];
        unsigned short no_of_outputs = 0;
        boolean weight_file_exists;

            // make WGT file name

        sprintf(fname, "%s.%s", name, "WGT");

            // create file object

        file parmfile(fname, input);

        weight_file_exists = parmfile.is.good();

            // get number of outputs

        if (weight_file_exists)
            parmfile.is >> no_of_outputs;

            // create network

        if (!weight_file_exists || parmfile.is.good())
            {
            no_in_pattern = cols_in_pattern * rows_in_pattern;
            sprintf(net_name, name);
            strupr(net_name);

            if ((ptr = (ART_Network *)new ART_Network(no_in_pattern,
                                                    no_of_outputs)) != NULL)
                {
                net = *ptr;
                ret = true;
                }

            }

            // get saved weights if file exists

        if (weight_file_exists)
            {
            parmfile.is.get(buffer, 80, ':');        // skip to ':'
            parmfile.is.get(c);                      // and skip ':'

            if (parmfile.is.good())
                parmfile.is >> net;

            if (parmfile.is.fail())     // failed to load weights properly
                {
                cls();
                centre_display(1, title_string);
                centre_display(2, sub_title_string);
                centre_display(4, "LOAD WEIGHTS");

                cout << "\a";
                centre_display(24,
                        "Error loading WGT file, hit any key to continue ");
                getch();
                }

            }
        }

    return (ret);
    }
// --------------------------------------------------------------------------

boolean train_net(ART_Network &net)
    {
    #if 0
    +====================================================+
    |  NAME : train_net                                  |
    +----------------------------------------------------+
    |  PARAMETERS : ART network                          |
    +----------------------------------------------------+
    |  RETURNS : false if memory error else true         |
    +----------------------------------------------------+
    |  SYNOPSIS : trains network to catagorise patterns  |
    +====================================================+
    #endif

    boolean err = false;
    char fname[_MAX_FNAME + _MAX_EXT + 2];
    unsigned int no_of_patterns, i, temp;
    double *input_pattern;
    FILE *file;


        // have we already got a trained net

    if (net.no_of_catagories())
        {
        ART_Network *ptr;

            // delete old net

        delete &net;

            // and create new one

        if ((ptr = (ART_Network *)new ART_Network(no_in_pattern)) != NULL)
            net = *ptr;
        else
            return(false);
        }

    cls();
    centre_display(1, title_string);
    centre_display(2, sub_title_string);
    centre_display(4, "TRAIN NETWORK");

        // get vigilance level

    move(22, 26);
    cout << "Enter Vigilance level : ";
    cin >> vigilance_factor;

    sprintf(fname, "%s.%s", net_name, "DEF");

        // open file and read patterns

    if ((file = fopen(fname, "r")) != NULL)
        {
        if ((fscanf(file, "NUMBER OF COLUMNS = %*d\n"))  == EOF)
            err = true;

        if (!err && (fscanf(file, "NUMBER OF ROWS = %*d\n") == EOF))
            err = true;

        if (!err && (fscanf(file, "NUMBER OF PATTERNS = %d\n",
                                                 &no_of_patterns) != 1))
            err = true;

        if (!err && (input_pattern = new double[no_in_pattern]) != NULL)
            {
            while (!err && no_of_patterns)
                {
                    // read pattern

                for (i = 0 ; !err && i < no_in_pattern ; i++)
                    {
                    if ((fscanf(file, " %d ", &temp) != 1))
                        err = true;
                    else
                        input_pattern[i] = temp ? 1.0 : 0.0;
                    }

                    // train network

                if (!err)
                    {
                    if (net.no_of_catagories() >= 26)   // 26 outputs max
                        vigilance_factor = 0.0;

                    draw_grid(GRID_ROW, input_pattern);
                    draw_outputs(OUTPUT_ROW, net.no_of_catagories(),
                                  net.train(input_pattern, vigilance_factor));

                    no_of_patterns--;
                    }
                }

            delete input_pattern;
            }
        else
            err = true;

        fclose(file);
        }

    if (err)
        {
        cout << "\a";
        centre_display(24, "Error loading DEF file, hit any key to continue ");
        getch();
        }

    return (true);
    }
// --------------------------------------------------------------------------

void run_net(ART_Network &net)
    {
    #if 0
    +==================================================+
    |  NAME : run_net                                  |
    +--------------------------------------------------+
    |  PARAMETERS : ART network                        |
    +--------------------------------------------------+
    |  RETURNS : nothing                               |
    +--------------------------------------------------+
    |  SYNOPSIS : runs network to catagorise patterns  |
    +==================================================+
    #endif

    double *input_pattern;
    unsigned short key, col;

        // create temporary input pattern array

    if ((input_pattern = new double[no_in_pattern]) != NULL)
        {
        unsigned int i, r, c;

        for (i = 0 ; i < no_in_pattern ; i++)
            input_pattern[i] = 0.0;

        col = 40 - (cols_in_pattern - cols_in_pattern / 2);
        c = r = 0;

            // get input pattern and activate net

        do {
            cls();
            centre_display(1, title_string);
            centre_display(2, sub_title_string);
            centre_display(4, "RUN NETWORK");

            draw_grid(GRID_ROW, input_pattern);

                // let user create input pattern

            do {
                move(GRID_ROW + 2 + r, col + c);
                key = getkey();

                switch (key)
                    {
                    case SPACE:
                        input_pattern[r * cols_in_pattern + c] =
                            (input_pattern[r * cols_in_pattern + c] ==
                                1.0) ? 0.0 : 1.0;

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

            move(22, 26);
            cout << "Enter Vigilance level : ";
            cin >> vigilance_factor;

                // activate and display network results

            draw_grid(GRID_ROW, input_pattern);
            draw_outputs(OUTPUT_ROW, net.no_of_catagories(),
                            net.activate(input_pattern, vigilance_factor));

            centre_display(24, "<Q>uit or any key to continue : ");
            key = getkey();
            } while (key != 'q' && key != 'q');

        delete input_pattern;
        }
    }
// --------------------------------------------------------------------------

void save_net(ART_Network &net)
    {
    #if 0
    +============================================+
    |  NAME : save_net                           |
    +--------------------------------------------+
    |  PARAMETERS : ART network                  |
    +--------------------------------------------+
    |  RETURNS : nothing                         |
    +--------------------------------------------+
    |  SYNOPSIS : saves network weights to file  |
    +============================================+
    #endif

    char fname[_MAX_FNAME + _MAX_EXT + 2];

    sprintf(fname, "%s.%s", net_name, "WGT");

        // create file object

    file parmfile(fname, output);

        // output all values to file ostream

    if (parmfile.os.good())
        parmfile.os << net.no_of_catagories() << " :";

    if (parmfile.os.good())
        parmfile.os << net;

    if (parmfile.os.fail())                            // has there been an error
        {
        cls();
        centre_display(1, title_string);
        centre_display(2, sub_title_string);
        centre_display(4, "SAVE WEIGHTS");

        cout << "\a";
        centre_display(24, "Error saving WGT file, hit any key to continue ");
        getch();
        }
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

    short r, c, n;
    char str[MAX_COLS + 5], *title = "Input Pattern";
    unsigned short col;

    n = 0;
    col = 40 - (cols_in_pattern - cols_in_pattern / 2);
    row += 2;
    str[cols_in_pattern + 4] = '\0';

        // display box

    for (c = 0 ; c < cols_in_pattern + 2; c++)
        str[c + 1] = '═';

    str[0] = '╔';
    str[cols_in_pattern + 3] = '╗';

    move(row - 1, col - 2);
    cout << str;

    str[0] = '╚';
    str[cols_in_pattern + 3] = '╝';

    move(row + rows_in_pattern, col - 2);
    cout << str;

    str[0] = '║';
    str[1] = ' ';
    str[cols_in_pattern + 3] = '║';
    str[cols_in_pattern + 2] = ' ';

        // and pattern

    for (r = 0 ; r < rows_in_pattern ; r++)
        {
        move(row + r, col - 2);

        for (c = 0 ; c < cols_in_pattern ; c++)
            {
            str[c + 2] = pattern[n++] ? '▒' : ' ';
            }

        cout << str;
        }

        // and title

    r = col + (cols_in_pattern - cols_in_pattern / 2) -
                            (strlen(title) - strlen(title) / 2);

    move(row - 2, r);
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
    char *title = "Output Catagories";
    unsigned short col;

    col = no_of_outputs * 2;
    col = 40 - (col - col / 2);
    row += 2;

        // draw box

    move(row - 1, col - 2);
    cout << "┌";
    move(row, col - 2);
    cout << "│";
    move(row + 1, col - 2);
    cout << "│";
    move(row + 2, col - 2);
    cout << "└";

        // and winning output

    for (c = 0 ; c < no_of_outputs ; c++)
        {
        move(row - 1, col + c * 2);
        cout << "─";

        move(row, col + c * 2);
        cout << form ("%c", 'A' + c);

        move(row + 1, col + c * 2);
        cout << (c == winner ? "■" : " ");

        move(row + 2, col + c * 2);
        cout << "─";

        move(row - 1, col + c * 2 + 1);
        cout << "─";
        move(row, col + c * 2 + 1);
        cout << " ";
        move(row + 1, col + c * 2 + 1);
        cout << " ";
        move(row + 2, col + c * 2 + 1);
        cout << "─";
        }

    move(row - 1, col + no_of_outputs * 2);
    cout << "┐";
    move(row, col + no_of_outputs * 2);
    cout << "│";
    move(row + 1, col + no_of_outputs * 2);
    cout << "│";
    move(row + 2, col + no_of_outputs * 2);
    cout << "┘";

        // and title

    c = col + no_of_outputs - (strlen(title) - strlen(title) / 2);
    move(row - 2, c);
    cout << title;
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

    if ((key = getch()) == 0)
        key = getch() << 8;

    return (key);
    }
// -------------------------- END OF FILE ----------------------------------
