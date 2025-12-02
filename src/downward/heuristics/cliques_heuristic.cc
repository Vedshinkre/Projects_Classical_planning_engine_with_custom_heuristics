#include "downward/heuristics/cliques_heuristic.h"

#include "downward/heuristic.h"

#include "downward/utils/not_implemented.h"

#include "downward/plugins/plugin.h"

using namespace std;

namespace pdbs {

class CliquesHeuristic : public Heuristic {
public:
    CliquesHeuristic(
        const std::shared_ptr<ClassicalPlanningTask>& task,
        std::vector<Pattern> patterns);

    int compute_heuristic(const State& state) override;
};

CliquesHeuristic::CliquesHeuristic(
    const shared_ptr<ClassicalPlanningTask>& task,
    vector<Pattern> patterns)
    : Heuristic(task)
{
    // TODO: implement!
    (void)patterns;
    utils::not_implemented();
}

int CliquesHeuristic::compute_heuristic(const State& state)
{
    // TODO: implement!
    (void)state;
    utils::not_implemented();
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
