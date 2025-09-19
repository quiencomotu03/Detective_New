import openai
#독립적인 테스트 코드
# OpenAI API 키 설정
openai.api_key = "YOUR_API_KEY"

# 테스트 메시지
def test_chat():
    response = openai.ChatCompletion.create(
        model="gpt-3.5-turbo",
        messages=[
            {"role": "system", "content": "You are a helpful assistant."},
            {"role": "user", "content": "How are you?"}
        ]
    )
    print(response['choices'][0]['message']['content'])

if __name__ == "__main__":
    test_chat()
