#include "anagram.h"
#include <iostream>
#include <fstream>

/***
An AnagramDict constructor. This Constructor takes in a filepath
and then creates a binary tree out of all the words inside the 
binary tree. 

Input: 
std::string filename - the path to the file

Output:
N/A
***/
AnagramDict::AnagramDict(std::string filename) {
    filename_ = filename;
    std::string path = "dictionaries/" + filename_;
    std::ifstream file;
    file.open(path.c_str());

    std::string word;
    // Parse through file
    while (file >> word){
	addWord(word);
    }

	// Close file
        file.close();
}

/***
An AnagramDict member function. This function sorts the given word in 
lexicographical order

Input: 
std::string word - the word that needs to be sorted

Output:
std::string - the sorted version of the input
***/
std::string AnagramDict::sortWord(std::string word) {
   std::string copy(word);
   std::sort(copy.begin(), copy.end());
   return copy;
}

/***
An AnagramDict member function. This function adds a word to the tree.
If the words sorted version already exists in the tree add it to the linked
list of that node. If the sorted word does not exist in the tree create a new
node and insert it into the tree
Duplicated words should not be added to the tree.
Input: 
std::string word - the word that needs to inserted

Output:
N/A
***/
void AnagramDict::addWord(std::string word) {
    // Check if sorted word is already in tree
    std::string sorted = sortWord(word);
    std::list<std::string>::iterator it;


    // Node exists in tree
    Node<std::string, std::list<std::string> > * node = tree.find_node(sorted);
    if (node != NULL){
	std::list<std::string> string_list = node->getData();

	// Iterate through list to find duplicates
	 for (it = string_list.begin(); it != string_list.end(); it++){
	    // Check if word is already in tree
		if (word == *it)	// Word already in list; no need to add
	           return;

	}
	string_list.push_back(word);
	node->setData(string_list);

    }
    else {	// Node does not exist in tree
	// Create node
	std::list<std::string> word_list (1, word);
	Node<std::string, std::list<std::string> > * new_node = new Node<std::string, std::list<std::string> > (sortWord(word), word_list);
	this->tree.insert_node(this->tree.getRoot(), new_node);
    }
}

/***
An AnagramDict member function. Does a preorder, postorder, or inorder traversal
and then prints out all the anagrams and words.

The output file should be the traversal order of the tree, but only the data on each line. 
View on wiki for more information. 

Input: 
std::string order - The type of order you want to traverse. Can be "pre", "post", "in"

Output:
N/A
***/
void AnagramDict::saveAnagrams(std::string order) {
    std::string path = "output/" + order+"_"+ filename_;
    std::ofstream file;
    file.open(path.c_str());
    if(!file.is_open()) {
        //create new file
        file.open(path.c_str(),std::ios::out);
    }

    // Create list for output text
    std::list<Node<std::string, std::list<std::string> > > output_ls;
    std::list<Node<std::string, std::list<std::string> > >::iterator node;

    if (order == "pre"){
	tree.pre_order(tree.getRoot(), output_ls);

	// Each node has a list; output list until end
	for (node = output_ls.begin(); node != output_ls.end(); node++){
	    std::list<std::string> words = node->getData();
            while(!words.empty()){
                file << words.front() << " ";
                words.pop_front();
            }
	    file << std::endl;
	}
    }
    else if (order == "post"){
	tree.post_order(tree.getRoot(), output_ls);

        // Each node has a list; output list until end
        for (node = output_ls.begin(); node != output_ls.end(); node++){
            std::list<std::string> words = node->getData();
            while(!words.empty()){
                file << words.front() << " ";
		words.pop_front();
            }
	    file << std::endl;
        }
    }
    else if (order == "in"){
	tree.in_order(tree.getRoot(), output_ls);

        // Each node has a list; output list until end
        for (node = output_ls.begin(); node != output_ls.end(); node++){
	    std::list<std::string> words = node->getData();
            while(!words.empty()){
                file << words.front() << " ";
                words.pop_front();
            }
            file << std::endl;
        }
    }

    // Close the file
    file.close();
}
