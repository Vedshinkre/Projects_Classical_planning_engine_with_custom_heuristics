#include "downward/heuristics/ff_heuristic.h"

#include "downward/plugins/plugin.h"

#include "downward/utils/not_implemented.h"

using namespace std;

namespace ff_heuristic {

class FFHeuristic : public DeleteRelaxedPlanHeuristic {
public:
    FFHeuristic(
        const std::shared_ptr<ClassicalPlanningTask>& task,
        std::shared_ptr<BestSupporterFunction> best_supporter_function);

    /**
     * @brief Returns a delete-relaxed plan paired with its cost, if existent,
     * and std::nullopt otherwise.
     *
     * @note Implementations are allowed to be non-deterministic, i.e., to
     * return different delete-relaxed plans when called multiple times on the
     * same state.
     *
     * @see DeleteRelaxedPlan
     */
    std::optional<DeleteRelaxedPlan>
    compute_relaxed_plan(const State& state) override;
};

// construction and destruction
FFHeuristic::FFHeuristic(
    const shared_ptr<ClassicalPlanningTask>& task,
    std::shared_ptr<BestSupporterFunction> best_supporter_function)
    : DeleteRelaxedPlanHeuristic(task)
{
    // TODO: implement if needed!
    (void)best_supporter_function;
}

std::optional<DeleteRelaxedPlan>
FFHeuristic::compute_relaxed_plan(const State& state)
{
    // TODO: implement!
    (void)state;
    utils::not_implemented();
}

std::unique_ptr<DeleteRelaxedPlanHeuristic> create_hff_heuristic(
    std::shared_ptr<ClassicalPlanningTask> task,
    std::shared_ptr<BestSupporterFunction> best_supporter_function)
{
    return std::make_unique<FFHeuristic>(
        std::move(task),
        std::move(best_supporter_function));
}

class FFHeuristicFeature
    : public plugins::TypedFeature<Evaluator, DeleteRelaxedPlanHeuristic> {
public:
    FFHeuristicFeature()
        : TypedFeature("ff")
    {
        document_title("FF heuristic");

        add_heuristic_options_to_feature(*this, "ff");
        this->add_option<std::shared_ptr<BestSupporterFunction>>(
            "bsf",
            "The best supporter function",
            "hmax_bsf()");

        document_language_support("action costs", "supported");
        document_language_support("conditional effects", "supported");
        document_language_support(
            "axioms",
            "supported (in the sense that the planner won't complain -- "
            "handling of axioms might be very stupid "
            "and even render the heuristic unsafe)");

        document_property("admissible", "no");
        document_property("consistent", "no");
        document_property("safe", "yes for domains without axioms");
        document_property("preferred operators", "yes");
    }

    virtual shared_ptr<DeleteRelaxedPlanHeuristic>
    create_component(const plugins::Options& opts, const utils::Context&)
        const override
    {
        return create_hff_heuristic(
            std::get<0>(get_heuristic_arguments_from_options(opts)),
            opts.get<std::shared_ptr<BestSupporterFunction>>("bsf"));
    }
};

static plugins::FeaturePlugin<FFHeuristicFeature> _plugin;
} // namespace ff_heuristic
