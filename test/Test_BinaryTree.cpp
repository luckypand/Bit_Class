#include "_BinaryTree.h"

void Test_1()
{
	_BTNode* node1 = BuyNode(1);
	_BTNode* node2 = BuyNode(2);
	_BTNode* node3 = BuyNode(3);
	_BTNode* node4 = BuyNode(4);
	_BTNode* node5 = BuyNode(5);
	_BTNode* node6 = BuyNode(6);
	_BTNode* node7 = BuyNode(7);

   
	node1->left = node2;
	node1->right = node4;
	node2->left = node3;
	node4->left = node5;
	node4->right = node6;
	node5->left = node7; 

    LevelOrder(node1);
}

void Test_2()
{
	_BTNode* node1 = BuyNode(1);
	_BTNode* node2 = BuyNode(2);    

    node1->left = node2;
    cout << BinaryTreeFind(node1,3) << endl;
}

void Test_3()
{

	_BTNode* node1 = BuyNode(1);
	_BTNode* node2 = BuyNode(2);
	_BTNode* node3 = BuyNode(3);
	_BTNode* node4 = BuyNode(4);
	_BTNode* node5 = BuyNode(5);
	_BTNode* node6 = BuyNode(6);
	_BTNode* node7 = BuyNode(7);

   
	node1->left = node2;
	node1->right = node4;
	node2->left = node3;
	node4->left = node5;
	node4->right = node6;
	node5->left = node7; 

    cout << TreeHeight(node1) << endl;

}

void Test_4()
{
    const char* a = "ABD###CE##F##";
    int i = 0;
    _BTNode* root = TreeCreate((char *)a,&i);
    PrevOrder(root);

    Destroy_tree(root);
}

int main()
{
    Test_4();

    cin.get();
}