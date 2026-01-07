#include "Pipeline.h"
#include "StageFactory.h"
#include <iostream>
#include <memory>

int main()
{
    Pipeline<int> p;
    p.addStage(StageFactory<int>::create(StageType::MultipleByTwo));
    p.addStage(StageFactory<int>::create(StageType::FilterStage));
    p.addStage(StageFactory<int>::create(StageType::SumAggregator));
    std::vector<int> input = {5, 10, 12};
    std::cout << p.run(input) << std::endl;

    Pipeline<std::string> p1;
    p1.addStage(StageFactory<std::string>::create(StageType::ToUpperStage));
    p1.addStage(StageFactory<std::string>::create(StageType::MinLengthFilter));
    p1.addStage(StageFactory<std::string>::create(StageType::ConcatAggregator));

    std::vector<std::string> v = {"hi", "hello", "world"};
    std::cout << p1.run(v);
}