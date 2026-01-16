#pragma once
#include <string>
#include <vector>
#include "Problem.h"

class CodeforcesHelper {
public:
    // 校验用户是否通过了指定题目
    static bool hasAccepted(const std::string& handle, const std::string& contestId, const std::string& index);

    // 获取用户的Codeforces Rating
    static int getRating(const std::string& handle);

    // 拉取所有题目（返回Problem对象数组）
    static std::vector<Problem> fetchAllProblems();
};