#include "list_header.h"

void ListMakeFailAndRecords(list_node_t* list_node, SLD* file)
{
    PRINTF_DBG("#--------start ListMakeFile--------#\n");

    static size_t counter = 0;
    counter++;

    assert(list_node != NULL);

    int dot = mkdir("list_history_tnt_dot", S_IRWXU | S_IRWXG | S_IRWXO);
    
    int png = mkdir("list_history_tnt_png", S_IRWXU | S_IRWXG | S_IRWXO);

    time_t rawtime;
    time(&rawtime);
    struct tm* time_info = localtime(&rawtime);

    strftime(file->time_filename, sizeof(file->time_filename), "%Y.%m.%d_%H.%M.%S.", time_info);

    snprintf(file->dot_filename, sizeof(file->dot_filename), 
             "list_history_tnt_dot/list_dump_graph_%s.%zu.dot", file->time_filename, counter);

    snprintf(file->png_filename, sizeof(file->png_filename),
             "list_history_tnt_png/list_dump_graph_%s.%zu.png", file->time_filename, counter);


    PRINTF_DBG("#--------end ListMakeFile--------#\n");
}


void ListFprintfHadingDot(FILE* dot_fp, const SLD* file)
{

    fprintf(dot_fp, "digraph \"Arhip %s\"\n{\n", file->time_filename);
    fprintf(dot_fp, "   splines = ortho;\n");
    fprintf(dot_fp, "   nodesep = 0.6;\n");
    fprintf(dot_fp, "   ranksep = 1.0;\n");
    fprintf(dot_fp, "   rankdir = LR;\n");
    fprintf(dot_fp, "   node [shape = Mrecord; style = filled;];\n");
    fprintf(dot_fp, "   edge [color = \"#071fa7\"];\n\n");
}


void ListFprintfNodesDot(list_node_t* list_node, FILE* dot_fp, const SLD* file)
    {
        assert(list_node != NULL);
        assert(dot_fp != NULL);
        assert(file != NULL);

        fprintf(dot_fp, "   V0 [label = \"index: 0 | elem: 0 | {prev: %d | next: %d}\"; fillcolor = \"#de83f3\"; color = \"#670785\"];\n", list_node->prev[0], list_node->next[0]);
        fprintf(dot_fp, "   ZERO [label = \"ZERO\"];\n");
        fprintf(dot_fp, "   { rank = same; ZERO; V0; }\n");
        fprintf(dot_fp, "       ZERO -> V0 [dir = both; color = \"#73086e\"];\n");


        for(size_t i = 0; i < list_len; i++)
        {
            if(i == 0 )
            {
                fprintf(dot_fp, "   \"V%zu\" [label = \"index: %zu | elem: %d | {prev: %d | next: %d}\";"
                        "fillcolor = \"#626356\"; color = \"#585114\"];\n",
                        i, i, list_node->data[i], list_node->prev[i], list_node->next[i]);
            }
            
            else if (list_node->prev[i] == -1)
            {
                fprintf(dot_fp, "   \"V%zu\" [label = \"index: %zu | elem: %d | {prev: %d | next: %d}\";"
                        "fillcolor = \"#56ac6c\"; color = \"#1a693b\"];\n", 
                        i, i, list_node->data[i], list_node->prev[i], list_node->next[i]);
                    if(list_node->free == i)
                    {
                        fprintf(dot_fp, "   FREE [label = \"FREE\"];\n");
                        fprintf(dot_fp, "   { rank = same; FREE; \"V%zu\"; }\n", i);
                        fprintf(dot_fp, "       FREE -> \"V%zu\" [dir = both; color = \"#73086e\"];\n", i);
                    }
            }
            
            else 
            {
                fprintf(dot_fp, "   \"V%zu\" [label = \"index: %zu | elem: %d | {prev: %d | next: %d}\";" 
                        "fillcolor = \"#ccd39f\"; color = \"#585114\"];\n", 
                        i, i, list_node->data[i], list_node->prev[i], list_node->next[i]);

                if(list_node->head == i)
                {
                    fprintf(dot_fp, "   HEAD [label = \"HEAD\"];\n");
                    fprintf(dot_fp, "   { rank = same; HEAD; \"V%zu\"; }\n", i);
                    fprintf(dot_fp, "       HEAD -> \"V%zu\" [dir = both; color = \"#73086e\"];\n", i);
                }

                if(list_node->tail == i)
                {
                    fprintf(dot_fp, "   TAIL [label = \"TAIL\"];\n");
                    fprintf(dot_fp, "   { rank = same; TAIL; \"V%zu\"; }\n", i);
                    fprintf(dot_fp, "       TAIL -> \"V%zu\" [dir = both; color = \"#73086e\"];\n", i);
                }
            }

        }
    }

void ListFPrintfConnectNode(list_node_t* list_node, FILE* dot_fp, const SLD* file)
{
    assert(list_node != NULL);
    assert(dot_fp != NULL);
    assert(file != NULL);
    
    for(size_t i = 0; i < list_len - 1; i++)
    {
        fprintf(dot_fp, "   \"V%zu\" -> \"V%zu\" [style = invis];\n", i, i + 1);
    }

    for (size_t i = 0; i < list_len; i++)
    {
        int next_index = list_node->next[i];

        if (next_index < 0 || next_index >= list_len)
        {
            fprintf(stderr,
                    "Invalid next[%zu] = %d\n",
                    i, next_index);
            continue;
        }

        /* Показываем конец свободной цепочки без связи с V0. */
        if (list_node->prev[i] == -1 && next_index == 0)
            continue;

        const char* color = "#f12222";

        if (list_node->prev[i] == -1 || list_node->prev[next_index] == (int)i)
        {
            color = "#2b0e81";
        }

        fprintf(dot_fp, "   \"V%zu\" -> \"V%d\" [dir = both; constraint = false; color = \"%s\"];\n", i, next_index, color);
    }
}

int ListMakePngDump(const char* dot_file, const char* png_file)
{
    assert(dot_file != NULL);
    assert(png_file != NULL);

    char command[MAX_SIZE] = {0};

    snprintf(command, sizeof(command), "dot -Tpng \"%s\" -o \"%s\"", dot_file, png_file);

    if (system(command) != 0)  
    {
        printf("Не удалось создать PNG-файл\n");
        return ERROR_FILE;
    }

    return LIST_OK;
}

list_elem ListDumpDotAndPng(list_node_t* list_node, const SLD* file)
{
    assert(list_node != NULL);
    assert(file != NULL);

    FILE* dot_fp = fopen(file->dot_filename, "w");
    assert(dot_fp != NULL);

    ListFprintfHadingDot(dot_fp, file);
    ListFprintfNodesDot(list_node, dot_fp, file);

    fprintf(dot_fp, "\n");

    ListFPrintfConnectNode(list_node, dot_fp, file);

    fprintf(dot_fp, "}\n");
    assert(fclose(dot_fp) == 0);

    ListMakePngDump(file->dot_filename, file->png_filename);

    return LIST_OK;
}

void ListMakeHTML(list_node_t* list_node, const SLD* file_time, FILE* html_file)
{
    assert(list_node != NULL);
    assert(file_time != NULL);
    assert(html_file != NULL);

    fprintf(html_file, "<pre>\n");
    fprintf(html_file, "////////////////////////////////////////\n");

    FPRINTF_INFORM(html_file);

    fprintf(html_file, "NEW DUMP\n");
    fprintf(html_file, "////////////////////////////////////////\n");

    if (ListDumpDotAndPng(list_node, file_time) != LIST_OK)
    {
        fprintf(html_file, "Dump creation failed\n");
        fprintf(html_file, "</pre>\n");
        return;
    }

    fprintf(html_file, "</pre>\n");

    fprintf(html_file, "<img src=\"%s\" alt=\"List state\">\n",file_time->png_filename);
}