#include "merge_sort.h"

void print_list_test(Node *in)
{
    Node * curr = in;
    while(curr!=NULL)
    {
        printf("%d -> ",curr->val);
        curr = curr->next;
    }
    printf("NULL\n");
    return;
}

void test0(const char* filename)
{
    printf("Test split_ll on %s\n", filename);
    Node *list = make_ll_from_file(filename);
    printf("Original list:\n");
    print_list_test(list);
    Node *split = split_ll(list);
    printf("First half:\n");
    print_list_test(list);
    printf("Second half:\n");
    print_list_test(split);

    free_list(list);
    free_list(split);
    return;
}

void test1(const char* filename1, const char* filename2)
{
    printf("Test merge_ordered_ll on %s and %s\n", filename1, filename2);
    Node *list1 = make_ll_from_file(filename1);
    Node *list2 = make_ll_from_file(filename2);
    printf("First list:\n");
    print_list_test(list1);
    printf("Second list:\n");
    print_list_test(list2);
    
    Node *list_merged = merge_ordered_ll(list1, list2);
    printf("Merged list:\n");
    print_list_test(list_merged);

    free_list(list_merged);
    return;
}

void test2(const char* filename)
{
    printf("Test merge_sort on %s\n", filename);
    Node *list = make_ll_from_file(filename);
    printf("Original list:\n");
    print_list_test(list);

    Node *sorted_list = merge_sort(list);
    printf("Sorted list:\n");
    print_list_test(sorted_list);

    free_list(sorted_list);
    return;
}

int main(int argc, char *argv[]) {
    if (argc < 2){
        printf("Enter Test Number & Input File: 0 for split_ll, 1 for merge_ordered_ll, 2 for merge_sort ie './merge_sort_test 0 test_files/test1.txt'");
    }

    int test_num = atoi(argv[1]);
    if(test_num == 0) {
        if (argc < 3) {
            test0("test_files/test1.txt");
        }
        else {
            test0(argv[2]);
        }
    }
    else if(test_num == 1) {
        if (argc < 4) {
            test1("test_files/test1.txt", "test_files/test2.txt");
        }
        else {
            test1(argv[2], argv[3]);
        }
    }
    else if(test_num == 2) {
        if (argc < 3) {
            test2("test_files/test3.txt");
        }
        else {
            test2(argv[2]);
        }
    }
    else {
        printf("Enter Test Number & Input File: 0 for split_ll, 1 for merge_ordered_ll, 2 for merge_sort ie './merge_sort_test 0 test_files/test1.txt'");
    }
    return 0;
}