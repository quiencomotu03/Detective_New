import subprocess

def start_flask_server():
    try:
        subprocess.Popen(["python", "C:/Users/quien/Documents/Unreal Projects/GAS_Prev/Python/AI_Python/app.py"])
        print("Flask server started.")
    except Exception as e:
        print(f"Error starting Flask server: {e}")
    
