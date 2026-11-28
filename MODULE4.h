#ifndef MODULE4_H
#define MODULE4_H

#include <iostream>
#include "LINKEDLIST.h"
#include "MODELS.h"
#include "MODULE1.h"

void printParcelLine(Parcel* parcel)
{
    cout << "Tracking ID: " << parcel->trackingId << " | Customer: " << parcel->customerId << " | " << parcel->source << " -> " << parcel->destination << " | Priority: " << parcel->priority << " | " << statusToText(parcel->status) << endl;
}

struct BSTNode
{
    Parcel* parcel;
    BSTNode* left;
    BSTNode* right;
};

class ParcelBST
{
private:
    BSTNode* root;
    int count;

    int heightOf(BSTNode* node)
    {
        if (node == nullptr)
        {
            return 0;
        }
        int leftHeight = heightOf(node->left);
        int rightHeight = heightOf(node->right);
        if (leftHeight > rightHeight)
        {
            return leftHeight + 1;
        }
        return rightHeight + 1;
    }

    void destroy(BSTNode* node)
    {
        if (node == nullptr)
        {
            return;
        }
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    void inorder(BSTNode* node)
    {
        if (node == nullptr)
        {
            return;
        }
        inorder(node->left);
        printParcelLine(node->parcel);
        inorder(node->right);
    }

    void preorder(BSTNode* node)
    {
        if (node == nullptr)
        {
            return;
        }
        cout << node->parcel->trackingId << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void printSideways(BSTNode* node, int depth)
    {
        if (node == nullptr)
        {
            return;
        }
        printSideways(node->right, depth + 1);
        for (int i = 0; i < depth; i++)
        {
            cout << "    ";
        }
        cout << node->parcel->trackingId << endl;
        printSideways(node->left, depth + 1);
    }

public:
    ParcelBST()
    {
        root = nullptr;
        count = 0;
    }

    ~ParcelBST()
    {
        destroy(root);
    }

    bool insert(Parcel* parcel)
    {
        if (parcel == nullptr)
        {
            return false;
        }
        BSTNode* node = new BSTNode;
        node->parcel = parcel;
        node->left = nullptr;
        node->right = nullptr;
        if (root == nullptr)
        {
            root = node;
            count++;
            return true;
        }
        BSTNode* current = root;
        while (true)
        {
            if (parcel->trackingId == current->parcel->trackingId)
            {
                delete node;
                return false;
            }
            if (parcel->trackingId < current->parcel->trackingId)
            {
                if (current->left == nullptr)
                {
                    current->left = node;
                    break;
                }
                current = current->left;
            }
            else
            {
                if (current->right == nullptr)
                {
                    current->right = node;
                    break;
                }
                current = current->right;
            }
        }
        count++;
        return true;
    }

    Parcel* search(int trackingId, int& comparisons)
    {
        comparisons = 0;
        BSTNode* current = root;
        while (current != nullptr)
        {
            comparisons++;
            if (trackingId == current->parcel->trackingId)
            {
                return current->parcel;
            }
            if (trackingId < current->parcel->trackingId)
            {
                current = current->left;
            }
            else
            {
                current = current->right;
            }
        }
        return nullptr;
    }

    void displayInorder()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty." << endl;
            return;
        }
        inorder(root);
    }

    void displayPreorder()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty." << endl;
            return;
        }
        preorder(root);
        cout << endl;
    }

    void displayStructure()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty." << endl;
            return;
        }
        printSideways(root, 0);
    }

    int getHeight()
    {
        return heightOf(root);
    }

    int size()
    {
        return count;
    }
};

struct AVLNode
{
    Parcel* parcel;
    AVLNode* left;
    AVLNode* right;
    int height;
};

class ParcelAVL
{
private:
    AVLNode* root;
    int count;
    int rotationCount;

    int heightOf(AVLNode* node)
    {
        if (node == nullptr)
        {
            return 0;
        }
        return node->height;
    }

    void updateHeight(AVLNode* node)
    {
        int leftHeight = heightOf(node->left);
        int rightHeight = heightOf(node->right);
        if (leftHeight > rightHeight)
        {
            node->height = leftHeight + 1;
        }
        else
        {
            node->height = rightHeight + 1;
        }
    }

    int balanceFactor(AVLNode* node)
    {
        if (node == nullptr)
        {
            return 0;
        }
        return heightOf(node->left) - heightOf(node->right);
    }

    AVLNode* rotateRight(AVLNode* y)
    {
        AVLNode* x = y->left;
        AVLNode* middle = x->right;
        x->right = y;
        y->left = middle;
        updateHeight(y);
        updateHeight(x);
        rotationCount++;
        return x;
    }

    AVLNode* rotateLeft(AVLNode* x)
    {
        AVLNode* y = x->right;
        AVLNode* middle = y->left;
        y->left = x;
        x->right = middle;
        updateHeight(x);
        updateHeight(y);
        rotationCount++;
        return y;
    }

    AVLNode* insertNode(AVLNode* node, Parcel* parcel, bool& inserted)
    {
        if (node == nullptr)
        {
            AVLNode* created = new AVLNode;
            created->parcel = parcel;
            created->left = nullptr;
            created->right = nullptr;
            created->height = 1;
            inserted = true;
            return created;
        }
        int id = parcel->trackingId;
        if (id < node->parcel->trackingId)
        {
            node->left = insertNode(node->left, parcel, inserted);
        }
        else if (id > node->parcel->trackingId)
        {
            node->right = insertNode(node->right, parcel, inserted);
        }
        else
        {
            inserted = false;
            return node;
        }

        updateHeight(node);
        int balance = balanceFactor(node);

        if (balance > 1 && id < node->left->parcel->trackingId)
        {
            return rotateRight(node);
        }
        if (balance < -1 && id > node->right->parcel->trackingId)
        {
            return rotateLeft(node);
        }
        if (balance > 1 && id > node->left->parcel->trackingId)
        {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (balance < -1 && id < node->right->parcel->trackingId)
        {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    void destroy(AVLNode* node)
    {
        if (node == nullptr)
        {
            return;
        }
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    void inorder(AVLNode* node)
    {
        if (node == nullptr)
        {
            return;
        }
        inorder(node->left);
        printParcelLine(node->parcel);
        inorder(node->right);
    }

    void preorder(AVLNode* node)
    {
        if (node == nullptr)
        {
            return;
        }
        cout << node->parcel->trackingId << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void collect(AVLNode* node, LinkedList<Parcel*>& out)
    {
        if (node == nullptr)
        {
            return;
        }
        collect(node->left, out);
        out.pushBack(node->parcel);
        collect(node->right, out);
    }

    void printSideways(AVLNode* node, int depth)
    {
        if (node == nullptr)
        {
            return;
        }
        printSideways(node->right, depth + 1);
        for (int i = 0; i < depth; i++)
        {
            cout << "    ";
        }
        cout << node->parcel->trackingId << endl;
        printSideways(node->left, depth + 1);
    }

public:
    ParcelAVL()
    {
        root = nullptr;
        count = 0;
        rotationCount = 0;
    }

    ~ParcelAVL()
    {
        destroy(root);
    }

    bool insert(Parcel* parcel)
    {
        if (parcel == nullptr)
        {
            return false;
        }
        bool inserted = false;
        root = insertNode(root, parcel, inserted);
        if (inserted == true)
        {
            count++;
        }
        return inserted;
    }

    Parcel* search(int trackingId, int& comparisons)
    {
        comparisons = 0;
        AVLNode* current = root;
        while (current != nullptr)
        {
            comparisons++;
            if (trackingId == current->parcel->trackingId)
            {
                return current->parcel;
            }
            if (trackingId < current->parcel->trackingId)
            {
                current = current->left;
            }
            else
            {
                current = current->right;
            }
        }
        return nullptr;
    }

    void displayInorder()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty." << endl;
            return;
        }
        inorder(root);
    }

    void displayPreorder()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty." << endl;
            return;
        }
        preorder(root);
        cout << endl;
    }

    void displayStructure()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty." << endl;
            return;
        }
        printSideways(root, 0);
    }

    void collectInorder(LinkedList<Parcel*>& out)
    {
        collect(root, out);
    }

    int getHeight()
    {
        return heightOf(root);
    }

    int getRotations()
    {
        return rotationCount;
    }

    int size()
    {
        return count;
    }
};

class ParcelIndex
{
private:
    ParcelBST bst;
    ParcelAVL avl;

    int minimumHeight(int n)
    {
        int height = 0;
        int capacity = 0;
        while (capacity < n)
        {
            height++;
            capacity = capacity * 2 + 1;
        }
        return height;
    }

    void printResult(string label, ParcelBST& tree1, ParcelAVL& tree2, int probeId)
    {
        int bstSteps;
        int avlSteps;
        tree1.search(probeId, bstSteps);
        tree2.search(probeId, avlSteps);
        cout << label << endl;
        cout << "  BST height: " << tree1.getHeight() << " | search steps for ID " << probeId << ": " << bstSteps << endl;
        cout << "  AVL height: " << tree2.getHeight() << " | search steps for ID " << probeId << ": " << avlSteps
            << " | rotations: " << tree2.getRotations() << endl;
    }

public:
    bool add(Parcel* parcel)
    {
        bool addedBst = bst.insert(parcel);
        bool addedAvl = avl.insert(parcel);
        return addedBst && addedAvl;
    }

    Parcel* search(int trackingId, int& comparisons)
    {
        return avl.search(trackingId, comparisons);
    }

    void displaySorted()
    {
        avl.displayInorder();
    }

    void displayBSTStructure()
    {
        cout << "BST (root at left, right subtree on top):" << endl;
        bst.displayStructure();
    }

    void displayAVLStructure()
    {
        cout << "AVL (root at left, right subtree on top):" << endl;
        avl.displayStructure();
    }

    void displayPreorders()
    {
        cout << "BST preorder: ";
        bst.displayPreorder();
        cout << "AVL preorder: ";
        avl.displayPreorder();
    }

    void compare()
    {
        int n = avl.size();
        if (n == 0)
        {
            cout << "No parcels in the index. Register some parcels first." << endl;
            return;
        }

        LinkedList<Parcel*> sorted;
        avl.collectInorder(sorted);
        Parcel* largest = nullptr;
        ListNode<Parcel*>* node = sorted.getHead();
        while (node != nullptr)
        {
            largest = node->data;
            node = node->next;
        }

        cout << "Parcels in index: " << n << " | smallest possible height: " << minimumHeight(n) << endl;
        printResult("1) Trees built in registration order:", bst, avl, largest->trackingId);

        ParcelBST sortedBst;
        ParcelAVL sortedAvl;
        node = sorted.getHead();
        while (node != nullptr)
        {
            sortedBst.insert(node->data);
            sortedAvl.insert(node->data);
            node = node->next;
        }
        printResult("2) Same parcels inserted in ascending ID order (worst case for BST):", sortedBst, sortedAvl, largest->trackingId);
    }

    int size()
    {
        return avl.size();
    }

    int getBSTHeight()
    {
        return bst.getHeight();
    }

    int getAVLHeight()
    {
        return avl.getHeight();
    }
};

#endif
