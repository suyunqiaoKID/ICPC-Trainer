#pragma once
#include <string>

class CodeforcesHelper {
public:
    // 校验用户是否通过了指定题目
    // 返回true表示通过，false表示未通过或网络错误
    static bool hasAccepted(const std::string& handle, const std::string& contestId, const std::string& index);
};