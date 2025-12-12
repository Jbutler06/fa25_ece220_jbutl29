/* In this program, we implemented the functionality for a BST, including finding nodes, parent nodes, deleting nodes, inserting nodes, as well accessing and chnaging node values 
 * in addition to different traversels. This is done using C++ class system, allowing us to take advantage of member functions and template our class so that it can be
 * polymorphic under different types.
 *
 *
 *
*/

#include "binary.h"
using namespace std;

/***
A Tree Node constructor. Set all the
member variables (key_, data_, left, right)
of the Node class. 

Input: 
T key - The key for the node
Y data - The actual value from the node

Output:
N/A
***/
template <class T, class Y>
Node<T, Y>::Node(T key, Y data){
	this->key_ = key;
	this->data_ = data;
	this->left = NULL;
	this->right = NULL;
} 

/***
A Node member getter function. This returns the
key of the node. 

Input: 
N/A

Output:
T - returns the key of the node that is of type T
***/
template <class T, class Y>
T Node<T, Y>::getKey(){

   return (T) this->key_;
}

/***
A Node member getter function. This returns the
actual data of the node. 

Input: 
N/A

Output:
Y - Returns the data of the node that is of type Y
***/
template <class T, class Y>
Y Node<T, Y>::getData(){
   return (Y) this->data_;
}

/***
A Node member setter function. This sets the key
of a Node.

Input: 
T key - Sets the key of the Node of type T

Output:
N/A
***/
template <class T, class Y>
void Node<T, Y>::setKey(T key){
	this->key_ = key;
}

/***
A Node member setter function. This sets the actual
data of a Node.

Input: 
Y data - Sets the value of the Node of type Y

Output:
N/A
***/
template <class T, class Y>
void Node<T, Y>::setData(Y data){
	this->data_ = data;
}


/***
The BinaryTree constructor. Implicitly set the 
values of the member variables


Input: 
N/A

Output:
N/A
***/

template <class T, class Y>
BinaryTree<T,Y>::BinaryTree(){
	this->root = NULL;
}


/***
A BinaryTree Member fuction. This function takes in two arguments
and inserts a node. If the key already exists in the tree do nothing.

Input: 
Node<T,Y> *parent_node - The current root node
Node<T,Y> *data - The Node that you want to insert into the tree

Output:
N/A
***/
template <class T, class Y>
void BinaryTree<T,Y>::insert_node(Node<T,Y> *parent_node, Node<T,Y> *data){

	// Check to see if root is empty
	if (this->root == NULL) {
		this->root = data;
		return;
	}
	// Check to see if the current root is empty
	if (parent_node == NULL)
		return;

	// Check to see if key exists in tree already
	if (data->getKey() == parent_node->getKey()) {
                return;
        }
	// Check to see if node is less than or greater than parent node
	if (data->getKey() <= parent_node->getKey())
		if (parent_node->left == NULL)	// Check to see if left child is empty before insertion
			parent_node->left = data;
		else // Left child exists, go to left child
			return BinaryTree<T,Y>::insert_node(parent_node->left, data);
	else
		if (parent_node->right == NULL)
			parent_node->right = data;
		else
			return BinaryTree<T,Y>::insert_node(parent_node->right, data);
}

/***
A BinaryTree Member fuction. This function takes in one arguments
and finds the parent of a node given a key.
If the key does not exist in the tree return NULL.

Input: 
T key - The key of the node you are searching for.

Output:
Node<T,Y> * - returns the parent of the node you are searching for
***/
template <class T, class Y>
Node<T,Y> * BinaryTree<T,Y>::find_node_parent(T key){
	if (root){
		Node<T,Y> * node = find_node_parent(root, key);
		return node;
	}
	else
		return NULL;
}

/***
A BinaryTree Member fuction. This function takes in one arguments
and finds the node given a key.
If the key does not exist in the tree return NULL.

Input: 
T key - The key of the node you are searching for.

Output:
Node<T,Y> * - returns the node you are searching for
***/
template <class T, class Y>
Node<T,Y> * BinaryTree<T,Y>::find_node(T key){
	if (root){
		Node<T,Y> * node = find_node(root, key);
        	return node;
	}
	else
		return NULL;
}


/***
A BinaryTree Member fuction. This function deletes a node in
the binary tree. If the key does not exist do not do anything.

Input: 
T key - The key of the node you are trying to delete.

Output:
N/A
***/
template <class T, class Y>
void BinaryTree<T,Y>::delete_node(T key){
	root = delete_node(root, key);
}


/***
A BinaryTree helper fuction. This function deletes a node in
the binary tree. If the key does not exist in the tree return NULL.

Input: 
T key - The key of the node you are trying to delete.
Node<T,Y>*node - The root of the current subtree

Output:
Node<T,Y> * - The new root since the root can be deleted.
***/
template <class T, class Y>
Node<T,Y> * BinaryTree<T,Y>::delete_node(Node<T,Y>* node, T key){
	// Check to see if root exists; if not, do nothing
	if (node == NULL)
		return node;
	// Search for node to delete
	else if (key < node->getKey())
		node->left = delete_node(node->left, key);
	else if (key > node->getKey())
		node->right = delete_node(node->right, key);

	else	{	// key exists

		// Carry out deletion of node
		if (!node->left || !node->right) {
			delete node;
			return NULL;
		}

		else if (node->left == NULL){
			Node<T,Y>* temp = node->right;
			delete node;
			return temp;
		}

		else if (node->right == NULL){
			Node<T,Y>* temp = node->left;
			delete node;
			return temp;
		}
		else {	// Has two children
			// Get leftmost child (child that is the least amount greater than deleted node's left child
			Node<T,Y>* temp = node->right;

			while (temp->left){
				temp = temp->left;
			}

			node->setKey(temp->getKey());
			node->setData(temp->getData());
			node->right = delete_node(node->right, temp->getKey());

			}
		}
		return node;
}


/***
A BinaryTree helper fuction. This function finds the parent node of
a node with a given key for the binary tree. If the key does not exist in the tree return NULL.

Input: 
T key - The key of the node you are trying to find.
Node<T,Y>*node - The root of the current subtree

Output:
Node<T,Y> * - Returns the parent of the key you were searching for
***/
template <class T, class Y>
Node<T,Y> * BinaryTree<T,Y>::find_node_parent(Node<T,Y> *node,T key){
	// Check to see if node is empty; node not in tree
	if (node == NULL )
		return NULL;

	// Check if key is in left child; otherwise, check right
	if (node->left && (node->left->getKey() == key))
		return node;
	else if (node->right && (node->right->getKey() == key))
                return node;
	// key is not in either child, recurse

	if (key < node->getKey())
		return find_node_parent(node->left, key);
	else
		return find_node_parent(node->right, key);

}

/***
A BinaryTree helper fuction. This function finds the node with
a given key for the binary tree. If the key does not exist in
the tree return NULL.

Input: 
T key - The key of the node you are trying to find.
Node<T,Y>*node - The root of the current subtree

Output:
Node<T,Y> * - Returns the Node in the Tree
              for the key you were searching for
***/
template <class T, class Y>
Node<T,Y> * BinaryTree<T,Y>::find_node(Node<T,Y> *node,T key){
	// Check to see if node is empty
        if (node == NULL)
                return NULL;
        // Check if node with key is found
        if (node->getKey() == key)
                return node;

        // Key is not at current node; move on to next node

        if (key > node->getKey())
                return find_node(node->right, key);
        else
                return find_node(node->left, key);
}

/***
A BinaryTree member fuction. This function performs
pre_order traversal on the tree and stores the nodes
inside a list

Input: 
Node<T,Y> *node - The current root of the subtree
List<Node<T,Y>> - A list to store all the nodes.

Output:
N/A
***/
template <class T, class Y>
void BinaryTree<T,Y>::pre_order(Node<T,Y> *node, std::list<Node<T,Y> > &list){
	if (node == NULL)
		return;
	// Push current node and recurse to left and then right
	list.push_back(*node);
	if (node->left)	// Check if left child exists
		pre_order(node->left, list);
	if (node->right) // Check if right child exists
		pre_order(node->right, list);
}

/***
A BinaryTree member fuction. This function performs
in_order traversal on the tree and stores the nodes
inside a list

Input: 
Node<T,Y> *node - The current root of the subtree
List<Node<T,Y>> - A list to store all the nodes.

Output:
N/A
***/
template <class T, class Y>
void BinaryTree<T,Y>::in_order(Node<T,Y> *node, std::list<Node<T,Y> > &list){
	if (node == NULL)
		return;
	// Search left subtree
	if (node->left)
		in_order(node->left, list);
	// Push current node
	list.push_back(*node);

	// Search right subtree
	if (node->right)
		in_order(node->right, list);
}

/***
A BinaryTree member fuction. This function performs
post_order traversal on the tree and stores the nodes
inside a list

Input: 
Node<T,Y> *node - The current root of the subtree
List<Node<T,Y>> - A list to store all the nodes.

Output:
N/A
***/
template <class T, class Y>
void BinaryTree<T,Y>::post_order(Node<T,Y> *node, std::list<Node<T,Y> > &list){
	if (node == NULL)
		return;
	// Search right subtree
	if (node->left)
		post_order(node->left, list);

	if (node->right)
		post_order(node->right, list);

	list.push_back(*node);
}

/***
A BinaryTree getter fuction. This function gets
the current root of the binary tree.

Input: 
N/A
Output:
Outputs the root of the binary tree
***/
template <class T, class Y>
Node<T,Y> * BinaryTree<T,Y>::getRoot(){

   return this->root;
}


/***
The BinaryTree destructor. Make sure all
the TreeNodes that have been created get destroyed
and make sure there are no memory leaks.

Input: 
N/A

Output:
N/A
***/
template <class T, class Y>
BinaryTree<T,Y>::~BinaryTree(){
	// Free children, then current node. Recursively call delete node
	typename std::list<Node<T,Y> > list;
	post_order(this->root, list);
	// Create iterator for list
	typename std::list<Node<T,Y> >::iterator it;
	for (it = list.begin(); it != list.end(); it++){
		delete_node(it->getKey());
	}
}

template class Node<int, std::string>;
template class Node<std::string, std::string>;
template class Node<int, int>;
template class Node<double, double>;
template class Node<std::string, long>;
template class Node<std::string, std::list<std::string> >;
template class Node<std::string, int >;

template class BinaryTree<std::string, std::list<std::string> >;
template class BinaryTree<std::string, std::string>;
template class BinaryTree<int, int>;
template class BinaryTree<int, std::string>;
template class BinaryTree<std::string, int>;
