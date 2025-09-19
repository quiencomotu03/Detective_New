#Flask 애플리케이션과 API 엔드포인트 관리
import os
import json
import logging
from dotenv import load_dotenv
from flask import Flask, jsonify, request
from flask_cors import CORS
import openai
from conversation_utils import generate_prompt, update_conversation, start_new_conversation

logging.basicConfig(level=logging.DEBUG)

# .env 파일 로드
load_dotenv()

# OpenAI API 키 가져오기
openai.api_key = os.getenv("OPENAI_API_KEY")

if not openai.api_key:
    logging.error("Error: OPENAI_API_KEY is not set in .env file.")
    exit(1)
else:
    logging.info("API Key successfully loaded!")

# Flask 앱 초기화
app = Flask(__name__)
CORS(app, resources={r"/npc": {"origins": ["http://localhost:3000", "http://your-frontend-domain.com"]}})

# Flask에서 Unreal Engine으로 명령 전달
def send_task_to_game(task, details):
    logging.debug(f"Sending task '{task}' with details: {details}")
    # Unreal Engine 연동 코드 작성

# NPC 응답 처리
@app.route('/npc', methods=['POST'])
def npc_response():
    try:
        data = request.json
        user_message = data.get("message", "").strip()
        npc_id = data.get("npc_id", "default_npc").strip()
        user_id = data.get("user_id", "anonymous").strip()

        if not user_message:
            logging.error("Empty 'message' field")
            return jsonify({"error": "Empty 'message' field"}), 400

        # 프롬프트 생성
        prompt = generate_prompt(user_id, npc_id, user_message)
        logging.debug(f"Generated Prompt: {prompt}")

        # OpenAI API 호출
        response = openai.ChatCompletion.create(
            model="gpt-3.5-turbo",
            messages=prompt
        )
        npc_reply = response['choices'][0]['message']['content']
        logging.info(f"OpenAI API Response: {npc_reply}")

        # 대화 기록 업데이트
        update_conversation(user_id, npc_id, "user", user_message)
        update_conversation(user_id, npc_id, "assistant", npc_reply)

        # JSON 응답 처리
        try:
            parsed_response = json.loads(npc_reply)  # JSON으로 변환
            if parsed_response.get("type") == "task":
                task = parsed_response.get("task")
                details = parsed_response.get("details", "Task executed successfully.")
                send_task_to_game(task, details)
                return jsonify({
                    "reply": f"Task '{task}' executed successfully.",
                    "task": task,
                    "details": details
                })
            elif parsed_response.get("type") == "info":
        # info 타입일 때는 info 내용만 반환
                return jsonify({"reply": parsed_response.get("info", "")})
            elif parsed_response.get("type") == "query":
                return jsonify({"reply": parsed_response["info"]})
            else:
                # JSON이지만 예상된 타입이 아닌 경우
                return jsonify({"reply": npc_reply})
            
        except json.JSONDecodeError:
            # JSON 응답이 아닐 경우 일반 텍스트로 처리
            logging.warning("AI returned non-JSON response, treating as plain text.")
            return jsonify({"reply": npc_reply})
        
    except openai.error.OpenAIError as e:
        logging.error(f"OpenAI API Error: {e}")
        return jsonify({"error": "OpenAI API error", "details": str(e)}), 500
    except Exception as e:
        logging.error(f"Server Error: {e}")
        return jsonify({"error": "Server error", "details": str(e)}), 500


if __name__ == "__main__":
    app.run(debug=True)
