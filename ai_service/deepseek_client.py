import requests

API_URL = "https://api.deepseek.com/v1/chat/completions"  # 替换为实际API地址
API_KEY = "sk-9e3f649f864840629bf44c2d878b48e7"  

def call_deepseek(prompt, temperature=0.7, model="deepseek-chat"):
    headers = {
        "Authorization": f"Bearer {API_KEY}",
        "Content-Type": "application/json"
    }
    data = {
        "model": model,
        "messages": [
            {"role": "system", "content": "你是一个算法训练计划专家。"},
            {"role": "user", "content": prompt}
        ],
        "temperature": temperature
    }
    resp = requests.post(API_URL, headers=headers, json=data, timeout=120)
    resp.raise_for_status()
    result = resp.json()
    return result["choices"][0]["message"]["content"]