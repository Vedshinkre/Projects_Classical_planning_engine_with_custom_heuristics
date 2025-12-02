#include "downward/heuristics/pdb_heuristic.h"

#include "downward/heuristic.h"

#include "downward/utils/not_implemented.h"

#include "downward/plugins/plugin.h"

using namespace std;

namespace pdbs {

class PDBHeuristic : public Heuristic {
public:
    PDBHeuristic(
        const std::shared_ptr<ClassicalPlanningTask>& task,
        const Pattern& pattern);

    int compute_heuristic(const State& ancestor_state) override;
};

PDBHeuristic::PDBHeuristic(
    const shared_ptr<ClassicalPlanningTask>& task,
    const Pattern& pattern)
    : Heuristic(task)
{
    // TODO: implement!
    (void)pattern;
    utils::not_implemented();
}

int PDBHeuristic::compute_heuristic(const State& state)
{
    // TODO: implement!
    (void)state;
    utils::not_implemented();
}

std::unique_ptr<Heuristic> create_pdb_heuristic(
    std::shared_ptr<ClassicalPlanningTask> task,
    std::vector<int> pattern)
{
    std::ranges::sort(pattern);

    return std::make_unique<pdbs::PDBHeuristic>(
        std::move(task),
        std::move(pattern));
}

class PDBHeuristicFeature : public plugins::TypedFeature<Evaluator, Heuristic> {
public:
    PDBHeuristicFeature()
        : TypedFeature("pdb")
    {
        document_subcategory("heuristics_pdb");
        document_title("Pattern database heuristic");
        document_synopsis("TODO");

        add_list_option<int>("pattern", "pattern for the PDB heuristic", "[]");
        add_heuristic_options_to_feature(*this, "pdb");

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
        return create_pdb_heuristic(
            std::get<0>(get_heuristic_arguments_from_options(opts)),
            opts.get_list<int>("pattern"));
    }
};

static plugins::FeaturePlugin<PDBHeuristicFeature> _plugin;
} // namespace pdbs
