#ifndef AVL_H
#define AVL_H

#include <iostream>
#include <string>
using namespace std;

template <class t>
class avl
{
private:
    struct avlnode
    {
        t info;
        string name;
        string dob;
        avlnode *left;
        avlnode *right;
        int height;

        avlnode(const t &x, const string &v1, const string &v2)
        {
            info = x;
            name = v1;
            dob = v2;
            left = NULL;
            right = NULL;
            height = 0;
        }
    };

    static const int ALLOWED_IMBALANCE = 1;
    avlnode *root;

    int height(avlnode *tr) const
    {
        return tr == NULL ? -1 : tr->height;
    }

    int maxVal(int a, int b) const
    {
        return (a > b) ? a : b;
    }

    // LL Rotation (Single rotation with left child)
    void rotateWithLeftChild(avlnode *&k2)
    {
        avlnode *k1 = k2->left;
        k2->left = k1->right;
        k1->right = k2;
        k2->height = maxVal(height(k2->left), height(k2->right)) + 1;
        k1->height = maxVal(height(k1->left), k2->height) + 1;
        k2 = k1;
    }

    // RR Rotation (Single rotation with right child)
    void rotateWithRightChild(avlnode *&k1)
    {
        avlnode *k2 = k1->right;
        k1->right = k2->left;
        k2->left = k1;
        k1->height = maxVal(height(k1->left), height(k1->right)) + 1;
        k2->height = maxVal(height(k2->right), k1->height) + 1;
        k1 = k2;
    }

    // LR Rotation (Double rotation with left child)
    void doubleWithLeftChild(avlnode *&k3)
    {
        rotateWithRightChild(k3->left);
        rotateWithLeftChild(k3);
    }

    // RL Rotation (Double rotation with right child)
    void doubleWithRightChild(avlnode *&k1)
    {
        rotateWithLeftChild(k1->right);
        rotateWithRightChild(k1);
    }

    // Rebalance node using reference-to-pointer
    void balance(avlnode *&tr)
    {
        if (tr == NULL)
            return;

        if (height(tr->left) - height(tr->right) > ALLOWED_IMBALANCE)
        {
            if (height(tr->left->left) >= height(tr->left->right))
                rotateWithLeftChild(tr);
            else
                doubleWithLeftChild(tr);
        }
        else if (height(tr->right) - height(tr->left) > ALLOWED_IMBALANCE)
        {
            if (height(tr->right->right) >= height(tr->right->left))
                rotateWithRightChild(tr);
            else
                doubleWithRightChild(tr);
        }

        tr->height = maxVal(height(tr->left), height(tr->right)) + 1;
    }

    // Insert student record and rebalance
    void insert(const t &x, const string &v1, const string &v2, avlnode *&tr)
    {
        if (tr == NULL)
        {
            tr = new avlnode(x, v1, v2);
        }
        else if (x < tr->info)
        {
            insert(x, v1, v2, tr->left);
        }
        else if (x > tr->info)
        {
            insert(x, v1, v2, tr->right);
        }
        else
        {
            cout << "Duplicate Register Number!\n";
            return;
        }

        balance(tr);
    }

    // Inorder traversal
    void disp1(avlnode *tr) const
    {
        if (tr != NULL)
        {
            disp1(tr->left);
            cout << tr->info << " - "
                 << tr->name << " - "
                 << tr->dob << endl;
            disp1(tr->right);
        }
    }

    // Preorder traversal
    void disp2(avlnode *tr) const
    {
        if (tr != NULL)
        {
            cout << tr->info << " - "
                 << tr->name << " - "
                 << tr->dob << endl;
            disp2(tr->left);
            disp2(tr->right);
        }
    }

    // Postorder traversal
    void disp3(avlnode *tr) const
    {
        if (tr != NULL)
        {
            disp3(tr->left);
            disp3(tr->right);
            cout << tr->info << " - "
                 << tr->name << " - "
                 << tr->dob << endl;
        }
    }

    // Search and display path
    bool search(const t &x, avlnode *tr) const
    {
        if (tr == NULL)
            return false;

        cout << tr->info;

        if (x == tr->info)
        {
            cout << "\nStudent Found!\n";
            cout << "Register Number: " << tr->info << endl;
            cout << "Name: " << tr->name << endl;
            cout << "Date of Birth: " << tr->dob << endl;
            return true;
        }

        if (x < tr->info)
        {
            if (tr->left != NULL)
                cout << " -> ";
            return search(x, tr->left);
        }
        else
        {
            if (tr->right != NULL)
                cout << " -> ";
            return search(x, tr->right);
        }
    }

    // Find minimum node
    avlnode *findmin(avlnode *tr) const
    {
        if (tr == NULL)
            return NULL;
        else if (tr->left == NULL)
            return tr;
        else
            return findmin(tr->left);
    }

    // Delete student record and rebalance
    bool remove(const t &x, avlnode *&tr)
    {
        if (tr == NULL)
            return false;

        bool deleted = false;

        if (x < tr->info)
        {
            deleted = remove(x, tr->left);
        }
        else if (x > tr->info)
        {
            deleted = remove(x, tr->right);
        }
        else if (tr->left != NULL && tr->right != NULL)
        {
            avlnode *temp = findmin(tr->right);
            tr->info = temp->info;
            tr->name = temp->name;
            tr->dob = temp->dob;
            deleted = remove(temp->info, tr->right);
        }
        else
        {
            avlnode *oldNode = tr;
            tr = (tr->left != NULL) ? tr->left : tr->right;
            delete oldNode;
            deleted = true;
        }

        balance(tr);
        return deleted;
    }

    // Display nodes having at least one child and one great-grandparent
    void special(avlnode *tr, int depth, bool &found) const
    {
        if (tr == NULL)
            return;

        if (depth >= 3 && (tr->left != NULL || tr->right != NULL))
        {
            cout << tr->info << " - "
                 << tr->name << " - "
                 << tr->dob << endl;
            found = true;
        }

        special(tr->left, depth + 1, found);
        special(tr->right, depth + 1, found);
    }

    // Trace path from root to a particular node
    void tracepath(avlnode *tr, const t &x) const
    {
        if (tr == NULL)
            return;

        cout << tr->info;

        if (tr->info == x)
            return;

        if (x < tr->info)
        {
            if (tr->left != NULL)
                cout << " -> ";
            tracepath(tr->left, x);
        }
        else
        {
            if (tr->right != NULL)
                cout << " -> ";
            tracepath(tr->right, x);
        }
    }

    // Display alternate records in inorder sequence
    void alternate(avlnode *tr, int &count) const
    {
        if (tr == NULL)
            return;

        alternate(tr->left, count);
        

        if (count % 2 == 0)
        {
            cout << "\nStudent Record: "
                 << tr->info << " - "
                 << tr->name << " - "
                 << tr->dob << endl;
            cout << "Path: ";
            tracepath(root, tr->info);
            cout << endl;
        }

        count++;
        alternate(tr->right, count);
    }

    // Make tree empty
    void makeempty(avlnode *&tr)
    {
        if (tr != NULL)
        {
            makeempty(tr->left);
            makeempty(tr->right);
            delete tr;
            tr = NULL;
        }
    }

public:
    avl()
    {
        root = NULL;
    }

    ~avl()
    {
        makeempty();
    }

    void insert(const t &x, const string &v1, const string &v2)
    {
        insert(x, v1, v2, root);
    }

    void search(const t &x) const
    {
        if (root == NULL)
        {
            cout << "\nTree is empty!\n";
            return;
        }

        cout << "\nSearch Path: ";
        if (!search(x, root))
            cout << "\nStudent Not Found!\n";
    }

    void remove(const t &x)
    {
        if (root == NULL)
        {
            cout << "Tree is empty!\n";
            return;
        }

        if (remove(x, root))
            cout << "Student record deleted successfully!\n";
        else
            cout << "Student Not Found!\n";
    }

    void inorder() const
    {
        cout << "\nINORDER TRAVERSAL\n";
        if (root == NULL)
            cout << "Tree is empty!\n";
        else
            disp1(root);
    }

    void preorder() const
    {
        cout << "\nPREORDER TRAVERSAL\n";
        if (root == NULL)
            cout << "Tree is empty!\n";
        else
            disp2(root);
    }

    void postorder() const
    {
        cout << "\nPOSTORDER TRAVERSAL\n";
        if (root == NULL)
            cout << "Tree is empty!\n";
        else
            disp3(root);
    }

    void specialNodes() const
    {
        cout << "\nStudents having at least one child "
             << "and one great-grandparent:\n";

        bool found = false;
        special(root, 0, found);
        if (!found)
            cout << "No matching student records found.\n";
    }

    void alternateRecords() const
    {
        cout << "\nALTERNATE STUDENT RECORDS\n";
        if (root == NULL)
        {
            cout << "Tree is empty!\n";
            return;
        }

        int count = 0;
        alternate(root, count);
    }

    void makeempty()
    {
        makeempty(root);
    }
};

#endif