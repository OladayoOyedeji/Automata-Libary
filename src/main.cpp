#include "Regular_Language.h"
#include "Context_Free_Language.h"

void print_menu()
{
    cout << "Regular Language: \n"
         << "\t[1] DFA acceptance\n"
         << "\t[2] NFA acceptance\n"
         << "\tRegular closed operators\n"
         << "\t\t[3] Complement of DFA\n"
         << "\t\t[4] Intersections of DFA\n"
         << "\t\t[5] Union of NFAs\n"
         << "\t\t[6] Concatenation os NFAs\n"
         << "\t\t[7] Klene Star of NFA\n"
         << "\t[8] DFA to NFA\n"
         << "\t[9] NFA to DFA (powerset construction)\n"
         << "\t[10] DFA minimization\n"
         << "\t[11] Regex acceptance\n"
         << "\t[12] NFA to Regex\n"
         << "\t[13] Regex to NFA\n"
         << "[99] Quit" << endl;;
}

int main()
{
    cout << "Automata Library 1.0\n";
    int input;
    
    print_menu();
    input = read_int("What do you want to test: ");

    while (input != 99)
    {
        switch (input)
        {
            case 1:
            {
                RegularLanguageTester::test_DFA_acceptance();
                break;
            }
            case 2:
            {
                RegularLanguageTester::test_NFA_acceptance();
                break;
            }
            case 3:
            {
                RegularLanguageTester::complement_of_DFA();
                break;
            }
            case 4:
            {
                RegularLanguageTester::intersection_of_DFA();
                break;
            }
            case 5:
            {
                RegularLanguageTester::union_of_NFA();
                break;
            }
            case 6:
            {
                RegularLanguageTester::concatenation_of_NFA();
                break;
            }
            case 7:
            {
                RegularLanguageTester::klene_star_NFA();
                break;
            }
            // case 8:
            // {
            //     RegularLanguageTester::DFA_to_NFA();
            //     break;
            // }
            case 9:
            {
                RegularLanguageTester::NFA_to_DFA_conversion();
                break;
            }
            case 10:
            {
                RegularLanguageTester::DFA_minimization();
                break;
            }
            default:
            {
                cout << "Not implemented" << endl;;
            }
        }
        input = read_int("What do you want to test: ");
    }
    
    return 0;
}
