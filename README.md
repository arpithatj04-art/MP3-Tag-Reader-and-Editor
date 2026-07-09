# 🎵 MP3 Tag Reader & Editor in C

A **command-line MP3 metadata management application** developed in **C** that allows users to **view and edit ID3v2 tags** of MP3 files. The application supports reading and modifying song metadata such as **Title, Artist, Album, Year, Genre, Comments, and Album Artwork (APIC)** while preserving the original audio data.

---

## 📌 Overview

MP3 files contain metadata stored in **ID3 tags**, which provide information about the audio file without affecting the actual music content. This project implements an efficient MP3 Tag Reader & Editor capable of parsing and modifying **ID3v2 metadata frames** using binary file handling techniques.

The application demonstrates low-level file manipulation, modular programming, and metadata processing in C.

---

## ✨ Features

- 📖 View MP3 metadata
- ✏️ Edit existing metadata
- 🎼 Modify Song Title
- 👤 Update Artist Name
- 💿 Change Album Name
- 📅 Edit Year
- 🎵 Update Genre
- 📝 Modify Comments
- 🖼️ Replace Album Artwork (APIC Frame)
- 💾 Preserves original MP3 audio data
- ⚡ Efficient binary file processing
- ✔️ User-friendly command-line interface

---

## 🛠 Technologies Used

- C Programming
- Binary File Handling
- Structures
- File I/O
- Command-Line Arguments
- String Manipulation
- Modular Programming

---

## 📂 Project Structure

```text
MP3-Tag-Reader-and-Editor/
│
├── mp3_main.c
├── edit.c
├── edit.h
├── view.c
├── view.h
├── enum.h
│
├── ip_sample.mp3
├── ip_input.mp3
├── ip_song.mp3
├── ip_tulasi.mp3
│
├── cover_img1.jpg
├── cover_img2.jpg
├── image.jpg
├── ip_dixit.jpg
├── ip_raghu.jpg
├── op_image.jpg
│
├── op_temp.mp3
└── README.md
```

---

## ⚙️ Supported Metadata Tags

| Option | Frame ID | Description |
|---------|----------|-------------|
| `-t` | TIT2 | Song Title |
| `-a` | TPE1 | Artist Name |
| `-A` | TALB | Album Name |
| `-y` | TYER | Year |
| `-C` | TCON | Genre |
| `-c` | COMM | Comments |
| `-i` | APIC | Album Artwork |

---

## 🚀 Compilation

Compile the project using GCC:

```bash
gcc *.c -o mp3tag
```

---

## ▶️ Usage

### View MP3 Metadata

```bash
./mp3tag -v sample.mp3
```

### Edit Song Title

```bash
./mp3tag -e -t "New Title" sample.mp3
```

### Edit Artist

```bash
./mp3tag -e -a "Artist Name" sample.mp3
```

### Edit Album

```bash
./mp3tag -e -A "Album Name" sample.mp3
```

### Edit Year

```bash
./mp3tag -e -y "2026" sample.mp3
```

### Edit Genre

```bash
./mp3tag -e -C "Pop" sample.mp3
```

### Edit Comments

```bash
./mp3tag -e -c "Sample Comment" sample.mp3
```

### Replace Album Artwork

```bash
./mp3tag -e -i cover_img1.jpg sample.mp3
```

---

## 💡 How It Works

### View Mode

The application reads the **ID3v2 header** and extracts metadata frames to display information such as:

- Song Title
- Artist
- Album
- Year
- Genre
- Comments
- Album Artwork Information

### Edit Mode

The application locates the selected metadata frame, updates its content with the new value, and rewrites the MP3 file while ensuring that the audio data remains unchanged.

---

## 📚 Concepts Demonstrated

- Binary File Processing
- ID3v2 Metadata Parsing
- APIC (Album Artwork) Frame Handling
- File Handling
- Structures
- String Manipulation
- Command-Line Argument Parsing
- Dynamic Memory Allocation
- Error Handling
- Modular Programming

---

## 🎯 Applications

- MP3 Metadata Management
- Music Library Organization
- Audio File Processing
- Multimedia Software Development
- Digital Media Management
- Learning Binary File Formats

---

## 🔮 Future Enhancements

- Support for ID3v2.4 tags
- Batch editing multiple MP3 files
- UTF-8 metadata support
- Playlist management
- Graphical User Interface (GUI)
- Drag-and-drop file support

---

## 👩‍💻 Author

**Arpitha T J**

Electronics and Communication Engineering Graduate

**Skills:** C Programming • File Handling • Binary File Processing • Data Structures • Embedded Systems

---

## 📄 License

This project is developed for **educational and learning purposes**.