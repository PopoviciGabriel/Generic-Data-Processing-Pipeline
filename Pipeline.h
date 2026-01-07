#pragma once
#include <vector>
#include <memory>
#include <cctype>
#include <string>

template<typename T>
class Stage{
public:
    virtual ~Stage() = default;
    virtual T process(const T& input) = 0;
};  // mama operatiilor

template<typename T>
class Pipeline{
    std::vector<std::unique_ptr<Stage<T>>> stages;  // operatiile pe care obiectul le sufera
public:
    void addStage(std::unique_ptr<Stage<T>> stage) {
        if(stage)
            stages.push_back(std::move(stage));
    } // adauga o operatie

    T run(const std::vector<T>& inputs) {
        T last_result{};
        for(const auto& val : inputs) {
            T current_value = val;
            for(const auto& stage : stages) {
                current_value = stage->process(current_value);
            }
            last_result = current_value;
        }
        
        return last_result;
    } // procesul prin care obiectul merge prin toate operatiile
};

template<typename T>
class MultipleByTwo : public Stage<T> 
{
public: 
    T process(const T& input) override {
        return input*2;
    }
};

template<typename T>
class FilterStage : public Stage<T> {
public:
    T process(const T& input) override {
        if(input < 0)
            return 0;
        else
            return input;
    }
};

template<typename T>
class SumAggregator : public Stage<T> {
private:
    T sum{};
public:
    T process(const T& input) override {
        sum += input;
        return sum;
    }
};

class ToUpperStage : public Stage<std::string> {
public:
    std::string process(const std::string& input) override {
        std::string result = input;
        for(char& c: result) 
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        return result;
    }
};

class MinLengthFilter : public Stage<std::string> {
    size_t minLen;
public:
    explicit MinLengthFilter(size_t n) : minLen(n) {}

    std::string process(const std::string& input) override {
        return input.size() < minLen ? "" : input;
    }
};

class ConcatAggregator : public Stage<std::string> {
    std::string result;
public:
    std::string process(const std::string& input) override {
        result += input;
        return result;
    }
};