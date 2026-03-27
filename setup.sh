#!/usr/bin/env bash

set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
BASE_DIR="$SCRIPT_DIR"

mkdir -p "$BASE_DIR/notes/sjtu-cpp"
mkdir -p "$BASE_DIR/notes/sjtu-data-structures"
mkdir -p "$BASE_DIR/notes/stanford-cs106l"
mkdir -p "$BASE_DIR/notes/stanford-cs106b"
mkdir -p "$BASE_DIR/implementations/data_structures"
mkdir -p "$BASE_DIR/implementations/algorithms"
mkdir -p "$BASE_DIR/visualizations"
mkdir -p "$BASE_DIR/leetcode/problems/arrays-strings"
mkdir -p "$BASE_DIR/leetcode/problems/linked-lists"
mkdir -p "$BASE_DIR/leetcode/problems/stacks-queues"
mkdir -p "$BASE_DIR/leetcode/problems/trees-graphs"
mkdir -p "$BASE_DIR/leetcode/problems/hashing"
mkdir -p "$BASE_DIR/leetcode/problems/recursion-backtracking"
mkdir -p "$BASE_DIR/leetcode/problems/dynamic-programming"
mkdir -p "$BASE_DIR/ai_tutor"
mkdir -p "$BASE_DIR/references"

touch \
  "$BASE_DIR/notes/sjtu-cpp/01_language_basics.md" \
  "$BASE_DIR/notes/sjtu-cpp/02_control_flow.md" \
  "$BASE_DIR/notes/sjtu-cpp/03_functions_and_modularity.md" \
  "$BASE_DIR/notes/sjtu-cpp/04_arrays_and_strings.md" \
  "$BASE_DIR/notes/sjtu-cpp/05_pointers_and_references.md" \
  "$BASE_DIR/notes/sjtu-cpp/06_classes_and_objects.md" \
  "$BASE_DIR/notes/sjtu-cpp/07_inheritance_and_polymorphism.md" \
  "$BASE_DIR/notes/sjtu-cpp/08_templates_and_stl.md" \
  "$BASE_DIR/notes/sjtu-data-structures/01_linear_list.md" \
  "$BASE_DIR/notes/sjtu-data-structures/02_stack_and_queue.md" \
  "$BASE_DIR/notes/sjtu-data-structures/03_string_and_kmp.md" \
  "$BASE_DIR/notes/sjtu-data-structures/04_tree_and_binary_tree.md" \
  "$BASE_DIR/notes/sjtu-data-structures/05_graph.md" \
  "$BASE_DIR/notes/sjtu-data-structures/06_search.md" \
  "$BASE_DIR/notes/sjtu-data-structures/07_sorting.md" \
  "$BASE_DIR/notes/sjtu-data-structures/08_advanced_structures.md" \
  "$BASE_DIR/notes/stanford-cs106l/01_cpp_foundations.md" \
  "$BASE_DIR/notes/stanford-cs106l/02_streams_and_io.md" \
  "$BASE_DIR/notes/stanford-cs106l/03_containers_and_iterators.md" \
  "$BASE_DIR/notes/stanford-cs106l/04_templates.md" \
  "$BASE_DIR/notes/stanford-cs106l/05_functions_and_lambdas.md" \
  "$BASE_DIR/notes/stanford-cs106l/06_operators_and_const.md" \
  "$BASE_DIR/notes/stanford-cs106l/07_smf_move_and_raii.md" \
  "$BASE_DIR/notes/stanford-cs106l/08_modern_cpp_summary.md" \
  "$BASE_DIR/notes/stanford-cs106b/01_collections_and_abstraction.md" \
  "$BASE_DIR/notes/stanford-cs106b/02_recursion.md" \
  "$BASE_DIR/notes/stanford-cs106b/03_algorithm_analysis.md" \
  "$BASE_DIR/notes/stanford-cs106b/04_priority_queue_and_heap.md" \
  "$BASE_DIR/notes/stanford-cs106b/05_hashing.md" \
  "$BASE_DIR/notes/stanford-cs106b/06_linked_structures.md" \
  "$BASE_DIR/notes/stanford-cs106b/07_trees_and_huffman.md" \
  "$BASE_DIR/notes/stanford-cs106b/08_graphs_and_backtracking.md" \
  "$BASE_DIR/implementations/data_structures/vector.cpp" \
  "$BASE_DIR/implementations/data_structures/singly_linked_list.cpp" \
  "$BASE_DIR/implementations/data_structures/doubly_linked_list.cpp" \
  "$BASE_DIR/implementations/data_structures/stack_array.cpp" \
  "$BASE_DIR/implementations/data_structures/stack_linked_list.cpp" \
  "$BASE_DIR/implementations/data_structures/queue_array.cpp" \
  "$BASE_DIR/implementations/data_structures/queue_linked_list.cpp" \
  "$BASE_DIR/implementations/data_structures/circular_queue.cpp" \
  "$BASE_DIR/implementations/data_structures/binary_tree.cpp" \
  "$BASE_DIR/implementations/data_structures/binary_search_tree.cpp" \
  "$BASE_DIR/implementations/data_structures/avl_tree.cpp" \
  "$BASE_DIR/implementations/data_structures/heap.cpp" \
  "$BASE_DIR/implementations/data_structures/disjoint_set_union.cpp" \
  "$BASE_DIR/implementations/data_structures/hash_table_chaining.cpp" \
  "$BASE_DIR/implementations/data_structures/hash_table_open_addressing.cpp" \
  "$BASE_DIR/implementations/data_structures/graph_adjacency_matrix.cpp" \
  "$BASE_DIR/implementations/data_structures/graph_adjacency_list.cpp" \
  "$BASE_DIR/implementations/data_structures/trie.cpp" \
  "$BASE_DIR/implementations/algorithms/binary_search.cpp" \
  "$BASE_DIR/implementations/algorithms/merge_sort.cpp" \
  "$BASE_DIR/implementations/algorithms/quick_sort.cpp" \
  "$BASE_DIR/implementations/algorithms/heap_sort.cpp" \
  "$BASE_DIR/implementations/algorithms/bfs.cpp" \
  "$BASE_DIR/implementations/algorithms/dfs.cpp" \
  "$BASE_DIR/implementations/algorithms/dijkstra.cpp" \
  "$BASE_DIR/implementations/algorithms/topological_sort.cpp" \
  "$BASE_DIR/implementations/algorithms/kmp.cpp" \
  "$BASE_DIR/visualizations/array_visualization.html" \
  "$BASE_DIR/visualizations/linked_list_visualization.html" \
  "$BASE_DIR/visualizations/stack_visualization.html" \
  "$BASE_DIR/visualizations/queue_visualization.html" \
  "$BASE_DIR/visualizations/tree_traversal_visualization.html" \
  "$BASE_DIR/visualizations/bst_visualization.html" \
  "$BASE_DIR/visualizations/heap_visualization.html" \
  "$BASE_DIR/visualizations/graph_traversal_visualization.html" \
  "$BASE_DIR/visualizations/sorting_visualization.html" \
  "$BASE_DIR/visualizations/dijkstra_visualization.html" \
  "$BASE_DIR/leetcode/README.md" \
  "$BASE_DIR/ai_tutor/index.html" \
  "$BASE_DIR/ai_tutor/README.md"

touch "$BASE_DIR/README.md"

echo "Project structure created under $BASE_DIR/"