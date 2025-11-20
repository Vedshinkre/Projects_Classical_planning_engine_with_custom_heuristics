#include "downward/heuristics/max_heuristic.h"

#include "downward/heuristics/best_supporter_function.h"

#include "downward/heuristic.h"

#include "downward/plugins/plugin.h"

#include "downward/utils/not_implemented.h"

using namespace std;

namespace max_heuristic {

class HMaxHeuristic : public Heuristic {
public:
    explicit HMaxHeuristic(const std::shared_ptr<ClassicalPlanningTask>& task);

    int compute_heuristic(const State& state) override;
};

class HMaxBestSupporterFunction : public BestSupporterFunction {
public:
    HMaxBestSupporterFunction(
        const std::shared_ptr<ClassicalPlanningTask>& task);

    void compute_best_supporters(const State& state) override;

    std::optional<OperatorID> get_best_supporter(const FactPair& fact) override;
};

// construction and destruction
HMaxHeuristic::HMaxHeuristic(const shared_ptr<ClassicalPlanningTask>& task)
    : Heuristic(task)
{
    // TODO: implement if needed!
}

int HMaxHeuristic::compute_heuristic(const State& state)
{
    // TODO: implement!
    (void)state;
    utils::not_implemented();
}

HMaxBestSupporterFunction::HMaxBestSupporterFunction(
    const shared_ptr<ClassicalPlanningTask>& task)
{
    // TODO: implement!
    (void)task;
    utils::not_implemented();
}

void HMaxBestSupporterFunction::compute_best_supporters(const State& state)
{
    // TODO: implement!
    (void)state;
    utils::not_implemented();
}

std::optional<OperatorID>
HMaxBestSupporterFunction::get_best_supporter(const FactPair& fact)
{
    // TODO: implement!
    (void)fact;
    utils::not_implemented();
}

std::unique_ptr<Heuristic>
create_hmax_heuristic(std::shared_ptr<ClassicalPlanningTask> task)
{
    return std::make_unique<HMaxHeuristic>(std::move(task));
}

std::unique_ptr<BestSupporterFunction>
create_hmax_best_supporter_function(std::shared_ptr<ClassicalPlanningTask> task)
{
    return std::make_unique<HMaxBestSupporterFunction>(std::move(task));
}

class HMaxHeuristicFeature
    : public plugins::TypedFeature<Evaluator, Heuristic> {
public:
    HMaxHeuristicFeature()
        : TypedFeature("hmax")
    {
        document_title("Max heuristic");

        add_heuristic_options_to_feature(*this, "hmax");

        document_language_support("action costs", "supported");
        document_language_support("conditional effects", "supported");
        document_language_support(
            "axioms",
            "supported (in the sense that the planner won't complain -- "
            "handling of axioms might be very stupid "
            "and even render the heuristic unsafe)");

        document_property("admissible", "yes for domains without axioms");
        document_property("consistent", "yes for domains without axioms");
        document_property("safe", "yes for domains without axioms");
        document_property("preferred operators", "no");
    }

    virtual shared_ptr<Heuristic>
    create_component(const plugins::Options& opts, const utils::Context&)
        const override
    {
        return create_hmax_heuristic(
            std::get<0>(get_heuristic_arguments_from_options(opts)));
    }
};

class HMaxBsfFeature
    : public plugins::
          TypedFeature<BestSupporterFunction, BestSupporterFunction> {
public:
    HMaxBsfFeature()
        : TypedFeature("hmax_bsf")
    {
        document_title("Max heuristic best supporter function");

        add_heuristic_options_to_feature(*this, "hmax_bsf");
    }

    virtual shared_ptr<BestSupporterFunction>
    create_component(const plugins::Options& opts, const utils::Context&)
        const override
    {
        return create_hmax_best_supporter_function(
            std::get<0>(get_heuristic_arguments_from_options(opts)));
    }
};

static plugins::FeaturePlugin<HMaxHeuristicFeature> _plugin;
static plugins::FeaturePlugin<HMaxBsfFeature> _plugin2;

} // namespace max_heuristic
