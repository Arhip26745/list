#include "list_header.h"
#include "dump.cpp"
#include "funk.cpp"

int main(int argc, char* argv[])
{
    list_node_t list_node_t1 = 
    {
        // .data {0, 0, 0, 0, 0, 0, 0},
        // .next {1, 2, 3, 4, 5, 6, 0},
        // .prev {-1, -1, -1, -1, -1, -1, -1},
        .tail = 0,
        .head = 0, 
        .free = 1
    };

    SLD file1 =
    {
        .png_filename = {0},
        .dot_filename = {0}
    };

    ListInitialize(&list_node_t1);

    ListPushAfter(&list_node_t1, 10, 0);
    ListPushAfter(&list_node_t1, 20, 0);
    ListPushAfter(&list_node_t1, 40, 0);
    ListPushAfter(&list_node_t1, 30, 0);
    ListDelete(&list_node_t1, 2);
    ListPushAfter(&list_node_t1, 49, 3);
    ListPushAfter(&list_node_t1, 100, 5);
    ListPushAfter(&list_node_t1, 60, 3);
        ListMakeFailAndRecords(&list_node_t1, &file1);
        

    FILE* html_file = fopen("list_dump.html", "a");
    assert(html_file != NULL);

    ListMakeHTML(&list_node_t1, &file1, html_file);
    // ListPushFront(&list_node_t1, 10);
    //     ListMakeFailAndRecords(&list_node_t1, &file1);
    //     ListDump(&list_node_t1, &file1);
    // ListPushFront(&list_node_t1, 20);
    //     ListMakeFailAndRecords(&list_node_t1, &file1);
    //     ListDump(&list_node_t1, &file1);
    // ListPushFront(&list_node_t1, 30);
    //     ListMakeFailAndRecords(&list_node_t1, &file1);
    //     ListDump(&list_node_t1, &file1);
    // ListPushBack(&list_node_t1, 40);
    //     ListMakeFailAndRecords(&list_node_t1, &file1);
    //     ListDump(&list_node_t1, &file1);

    assert(fclose(html_file) == 0);

    return 0;
}
