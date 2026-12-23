#include "avl.h"
#include <limits>

int main()
{
    avl<int> a;

    int ch;
    int x;
    int n;
    string v1, v2;

    do
    {
        cout << "\n===== STUDENT RECORD MANAGEMENT SYSTEM (AVL) =====";
        cout << "\n1. Insert Student";
        cout << "\n2. Display Inorder, Preorder and Postorder";
        cout << "\n3. Search Student";
        cout << "\n4. Delete Student";
        cout << "\n5. Display Students with Child and Great Grandparent";
        cout << "\n6. Trace Path and Display Alternate Records";
        cout << "\n7. Exit";
        cout << "\nEnter choice: ";

        if (!(cin >> ch))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (ch)
        {
            case 1:
                cout << "Enter Register Number (5 digits): ";
                cin >> x;

                if (x < 10000 || x > 99999)
                {
                    cout << "Register Number must be five digits!\n";
                    break;
                }

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Enter Student Name: ";
                getline(cin, v1);

                cout << "Enter Date of Birth: ";
                getline(cin, v2);

                a.insert(x, v1, v2);
                break;

            case 2:
                a.inorder();
                a.preorder();
                a.postorder();
                break;

            case 3:
                cout << "Enter Register Number to search: ";
                cin >> x;
                a.search(x);
                break;

            case 4:
                cout << "Enter Register Number to delete: ";
                cin >> n;
                a.remove(n);
                break;

            case 5:
                a.specialNodes();
                break;

            case 6:
                a.alternateRecords();
                break;

            case 7:
                cout << "Exiting Program...\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (ch != 7);

    return 0;
}
