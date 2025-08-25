🎵 MP3 Tag Reader and Editor
This is a simple MP3 Tag Reader and Editor project written in C.
It allows you to view and edit ID3 tags (like Title, Artist, Album, Year, Genre, Comment) in an MP3 file.

📂 Project Structure
MP3_TAGREADERANDEDITOR/ ├── .vscode/ # VSCode configuration (optional) ├── a.out # Output binary (after compilation) ├── main.c # Main driver code ├── viewpart.c # Code for viewing and editing MP3 tags ├── mp3tagreader.h # Header file with structures and function declarations ├── sample.mp3 # Sample MP3 file for testing ├── README.md # Project documentation

✨ Features
Read ID3v2 tag information from an MP3 file.
View fields like Title, Artist, Album, Year, Genre, Comment.
Edit specific tag fields and save the changes.
Works with a sample MP3 (sample.mp3).
⚙️ How to Compile
Use gcc to compile all .c files:

gcc *.c -o mp3tageditor

▶️ How to Run
bash
./mp3tageditor

✅ Tested On
GCC compiler
Linux / Windows (VSCode)

📝 Author
K.BhavaniSankar

📜 License
This project is for educational purposes only.
