import speech_recognition as sr
import pyttsx3
import webbrowser
import time
import serial
import wikipedia as wiki
from time import ctime
import numpy as np

# Inicializar reconhecedor
r = sr.Recognizer()

# ----- CONFIGURAÇÕES DO FILTRO DE RUÍDO -----
ENERGY_THRESHOLD = 300
NOISE_DURATION_LIMIT = 1.5
r.energy_threshold = ENERGY_THRESHOLD
r.dynamic_energy_threshold = False

# Conectar com Arduino
try:
    port = serial.Serial("COM7", 9600, timeout=1)
    time.sleep(2)  # tempo para o Arduino reiniciar
    print("Arduino conectado!")
except:
    port = None
    print("Arduino não conectado!")

# Função falar
def speak(texto):
    print(f"[FALANDO]: {texto}")
    engine = pyttsx3.init()
    voices = engine.getProperty('voices')
    for voice in voices:
        if "brazil" in voice.name.lower() or "português" in voice.name.lower():
            engine.setProperty('voice', voice.id)
            break
    engine.setProperty('volume', 1.0)
    engine.setProperty('rate', 150)
    engine.say(texto)
    engine.runAndWait()

# Verificar termos
def there_exists(terms, voice_data):
    return any(term in voice_data for term in terms)

# Gravar áudio
def record_audio(ask=False):
    with sr.Microphone() as source:
        if ask:
            speak(ask)
        print("Fale algo...")

        ruido_inicio = None
        while True:
            audio = r.listen(source)
            try:
                arr = np.frombuffer(audio.get_raw_data(), dtype=np.int16)
                energia = np.abs(arr).mean()
            except:
                continue

            if energia < ENERGY_THRESHOLD:
                if ruido_inicio is None:
                    ruido_inicio = time.time()
                elif time.time() - ruido_inicio >= NOISE_DURATION_LIMIT:
                    continue
            else:
                ruido_inicio = None

            try:
                voice_data = r.recognize_google(audio, language='pt-BR').lower()
                print(f">> {voice_data}")
                return voice_data
            except sr.UnknownValueError:
                continue
            except sr.RequestError:
                speak("Erro no serviço de reconhecimento.")

# Respostas
def respond(voice_data):
    print(f"Comando recebido: {voice_data}")

    if there_exists(['olá','oi','bom dia','boa tarde','hello'], voice_data):
        if port: port.write(b'p')
        speak("Olá, como posso ajudar você?")

    elif there_exists(["como você está","tudo bem"], voice_data):
        speak("Estou ótima, obrigada!")

    elif there_exists(["que horas são","horário"], voice_data):
        hora = ctime().split(" ")[3][:5]
        speak(f"Agora são {hora}")

    elif there_exists(["pesquise","procure por"], voice_data) and "youtube" not in voice_data:
        termo = voice_data.split("por")[-1]
        webbrowser.open(f"https://google.com/search?q={termo}")
        speak(f"Aqui está o que encontrei sobre {termo}")

    elif there_exists(["toque","reproduza","abra o youtube"], voice_data):
        termo = voice_data.replace("toque","").strip()
        webbrowser.open(f"https://www.youtube.com/results?search_query={termo}")
        speak(f"Tocando {termo}")

    elif there_exists(["resuma","resumo de"], voice_data):
        termo = voice_data.replace("resuma","").replace("resumo de","").strip()
        wiki.set_lang("pt")
        try:
            resumo = wiki.summary(termo, sentences=3)
            speak(resumo)
        except:
            speak("Não encontrei um resumo.")

    # -------- MOVIMENTOS CORRIGIDOS --------
    elif there_exists(["moon","moonwalk","dançar"], voice_data):
        if port: port.write(b'M')
        speak("Executando moonwalk")


    # -------- SMOOTH CRIMINAL --------
    elif there_exists(
        ["smooth criminal","dançar smooth criminal","toque smooth criminal","criminal"],
        voice_data
    ):
        speak("Preparando coreografia Smooth Criminal.")
        webbrowser.open("https://www.youtube.com/watch?v=NxzoWztII3U&list=RDNxzoWztII3U&start_radio=1")
        time.sleep(6)  # tempo para apertar play
        if port:
            port.write(b'K')
        speak("Grogu está dançando Smooth Criminal.")

    # 🛑 PARAR DANÇA
    elif there_exists(["grogu para", "para grogu", "parar", "pare"], voice_data):
        speak("Parando a dança.")
        if port:
            port.write(b'X')

    elif there_exists(["sair","tchau","encerrar"], voice_data):
        speak("Até logo!")
        if port:
            port.close()
        exit()

# Inicialização
speak("Bem-vindo à escola Ctrl Play!")
if port: port.write(b'p')

while True:
    voice_data = record_audio()
    if voice_data:
        respond(voice_data)
