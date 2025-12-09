#include "downward/heuristics/pdb_heuristic.h"

#include "downward/heuristic.h"
#include "downward/state.h"
#include "downward/pdbs/hstar.h"
#include "downward/pdbs/state_enumerator.h"

#include "downward/utils/not_implemented.h"

#include "downward/plugins/plugin.h"
#include "downward/tasks/syntactic_projection.h"

using namespace std;

namespace pdbs {

class PDBHeuristic : public Heuristic {
public:
    PDBHeuristic(
        const std::shared_ptr<ClassicalPlanningTask>& task,
        const Pattern& pattern);

    int compute_heuristic(const State& ancestor_state) override;
    std::shared_ptr<tasks::SyntacticProjection> abstract_task;
   StateEnumerator enumerator;
    std::vector<int> h_star_values;
    Pattern pattern;
};

PDBHeuristic::PDBHeuristic(
    const shared_ptr<ClassicalPlanningTask>& task,
    const Pattern& pattern)
    : Heuristic(task),abstract_task(std::make_shared<tasks::SyntacticProjection>(*task, pattern)),
    enumerator(abstract_task),
    pattern(pattern)
{
    h_star_values = compute_hstar_table(*abstract_task, enumerator);
}

int PDBHeuristic::compute_heuristic(const State& state)
{State abstract = abstract_task->compute_abstract_state(state);
    int index = enumerator.get_index(abstract);
return h_star_values[index];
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
