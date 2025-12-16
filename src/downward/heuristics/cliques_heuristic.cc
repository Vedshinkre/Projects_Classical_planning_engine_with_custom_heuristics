#include "downward/heuristics/cliques_heuristic.h"

#include "downward/heuristic.h"
#include "downward/state.h"
#include "downward/algorithms/max_cliques.h"
#include "downward/pdbs/hstar.h"
#include "downward/pdbs/state_enumerator.h"

#include "downward/utils/not_implemented.h"

#include "downward/plugins/plugin.h"
#include "downward/tasks/syntactic_projection.h"

using namespace std;

namespace pdbs {

class CliquesHeuristic : public Heuristic {
public:
    CliquesHeuristic(
        const std::shared_ptr<ClassicalPlanningTask>& task,
        std::vector<Pattern> patterns);

    int compute_heuristic(const State& state) override;
    std::vector<std::shared_ptr<tasks::SyntacticProjection>> abstract_tasks;
    std::vector<StateEnumerator> enumerators;
    std::vector<std::vector<int>> h_star_collections;
    std::vector<Pattern> multiple_patterns;
  //  std::vector<std::set<int>> graph;
    std::vector<std::vector<int>> pattern_cliques;
};

CliquesHeuristic::CliquesHeuristic(
    const shared_ptr<ClassicalPlanningTask>& task,
    vector<Pattern> patterns)
    : Heuristic(task),
    multiple_patterns(patterns)
{
// storing the arrays of abstract tasks, enumerators and h stars of each abstract task
    for (const Pattern& single_pattern : patterns)
    {
       shared_ptr<tasks::SyntacticProjection> current_task = std::make_shared<tasks::SyntacticProjection>(*task, single_pattern);
        abstract_tasks.push_back(current_task);
        StateEnumerator enumerator(current_task);
        enumerators.push_back(enumerator);
        std::vector<int> current_h_star_group = compute_hstar_table(*current_task, enumerator);
        h_star_collections.push_back(current_h_star_group);
    }
    // making the adjacency matrix for the clique calculation
    int number_patterns = patterns.size();
    std::vector<std::set<int>> graph;
    graph.resize(number_patterns);

    for (int i = 0; i < number_patterns; ++i){
        for (int j =i+1; j < number_patterns; ++j){
            bool independent = true;
            bool no_common_operator = true;
            int i_size = multiple_patterns[i].size();
            int j_size = multiple_patterns[j].size();
            // checking if two patterns share the same variables
            for (int k = 0; k < i_size; ++k)
            {
                for (int l = 0; l < j_size; ++l)
                {
                    if (multiple_patterns[i][k]== multiple_patterns[j][l])
                    {
                        independent = false;
                        break;
                    }
                }
                if (!independent) {
                    break;
                }
            }
            if (independent)
            { // checking if two variable-independent patterns have a common operator influencing both simultaneously
                for (OperatorProxy op : task->get_operators())
                {
                    bool operator_changes_i = false;
                    bool operator_changes_j = false;
                    for (const FactProxy& effect_fact : op.get_effects()) {
                        VariableProxy var = effect_fact.get_variable();
                        int var_id = var.get_id();
                        for (int k = 0; k < i_size; ++k)
                        {
                            if (multiple_patterns[i][k] == var_id)
                            {
                                operator_changes_i = true;
                                break;
                            }
                        }
                        for (int l = 0; l < j_size; ++l)
                        {
                            if (multiple_patterns[j][l] == var_id)
                            {
                                operator_changes_j = true;
                                break;
                            }
                        }
                    }
                    if (operator_changes_i && operator_changes_j)
                    {
                     no_common_operator = false;
                        break;
                    }
                }
                // when both patterns are purely independent we add them in the adjacency matrix
                if (no_common_operator)
                {
                    graph[i].insert(j);
                    graph[j].insert(i);
                }
            }
        }
    }
    // create list of cliques found
    auto cliques_found = max_cliques::compute_max_cliques(graph);
    for (const auto& clique_set : cliques_found) {
        pattern_cliques.emplace_back(clique_set.begin(), clique_set.end());
    }
}

int CliquesHeuristic::compute_heuristic(const State& state)
{   int number = multiple_patterns.size();

    std::vector<int> hp(number,Heuristic::DEAD_END);

     for  (int i = 0; i < number; i++)
     {  // stores heuristic value for every pattern for state
        std::vector<int>& j = h_star_collections[i];
         State abstract = abstract_tasks[i]->compute_abstract_state(state);
         int index = enumerators[i].get_index(abstract);
         int k = j[index];
         if (k == Heuristic::DEAD_END) {
             return Heuristic::DEAD_END;
         }
         hp[i]= k;
     }
    int best = 0;
    int size = pattern_cliques.size();
    for (int i = 0; i < size; ++i)
    {int b_size = pattern_cliques[i].size();
        int second_best = 0;
        for (int j = 0; j < b_size; ++j)
        {// adding the independent patterns heuristic values for the state
            int index = pattern_cliques[i][j];
            second_best = second_best+hp[index];
        }
       if (second_best > best)
       {// max of all heuritic values
           best = second_best;
       }
    }
     return best;
}

std::unique_ptr<Heuristic> create_cliques_heuristic(
    std::shared_ptr<ClassicalPlanningTask> task,
    std::vector<pdbs::Pattern> patterns)
{
    for (auto& pattern : patterns) {
        std::ranges::sort(pattern);
    }

    return std::make_unique<pdbs::CliquesHeuristic>(task, std::move(patterns));
}

class CliquesHeuristicFeature
    : public plugins::TypedFeature<Evaluator, Heuristic> {
public:
    CliquesHeuristicFeature()
        : TypedFeature("hcliques")
    {
        document_subcategory("heuristics_pdb");
        document_title("Canonical PDB");
        document_synopsis(
            "The canonical pattern database heuristic is calculated as "
            "follows. "
            "For a given pattern collection C, the value of the "
            "canonical heuristic function is the maximum over all "
            "maximal additive subsets A in C, where the value for one subset "
            "S in A is the sum of the heuristic values for all patterns in S "
            "for a given state.");

        add_list_option<Pattern>(
            "patterns",
            "patterns for the cliques heuristic",
            "[[]]");
        add_heuristic_options_to_feature(*this, "cpdbs");

        document_language_support("action costs", "supported");
        document_language_support("conditional effects", "not supported");
        document_language_support("axioms", "not supported");

        document_property("admissible", "yes");
        document_property("consistent", "yes");
        document_property("safe", "yes");
        document_property("preferred operators", "no");
    }

    virtual shared_ptr<Heuristic>
    create_component(const plugins::Options& opts, const utils::Context&)
        const override
    {
        return create_cliques_heuristic(
            std::get<0>(get_heuristic_arguments_from_options(opts)),
            opts.get_list<Pattern>("patterns"));
    }
};

static plugins::FeaturePlugin<CliquesHeuristicFeature> _plugin;
} // namespace pdbs
