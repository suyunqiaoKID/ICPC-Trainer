from fastapi import FastAPI, HTTPException
from pydantic import BaseModel
from deepseek_client import call_deepseek

app = FastAPI()

class ProblemInfo(BaseModel):
    id: str
    name: str
    rating: int
    tags: list

class PlanRequest(BaseModel):
    username: str
    rating: int
    solved_problems: list
    target: str
    problems: list[ProblemInfo]
    daily_time: int = 2

@app.post("/generate_plan")
def generate_plan(req: PlanRequest):
    # 精选未做题目
    candidates = [
        {
            "id": p.id,
            "name": p.name,
            "rating": p.rating,
            "tags": p.tags
        }
        for p in req.problems if p.id not in req.solved_problems
    ][:20]  # 只取前20道
    prompt = f"""
        你是一个专业的算法竞赛训练计划制定专家。

        【用户信息】
        - 用户名：{req.username}
        - 当前Rating：{req.rating}
        - 已做题：{req.solved_problems}
        - 训练目标：{req.target}
        - 每日可用训练时间：{req.daily_time} 小时

        【可选题库（仅可从下列题目中推荐）】
        {candidates}

        请只从上述题库中为用户推荐题目，生成科学的训练计划，输出格式为JSON，结构如下：
        {{
        "plan": [
            {{"day": 1, "problems": [{{"id": "1001A", "name": "Watermelon", "rating": 800, "tags": ["math"]}}, ...]}},
            ...
        ],
        "summary": "本周建议：……"
        }}
    """
    try:
        result = call_deepseek(prompt)
        return {"plan": result}
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))