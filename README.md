# One-Hot Encoder (C)

A C program that converts text-based question-answer pairs into vectors using one-hot encoding.

## 🎯 About The Project

This program reads question-answer pairs from a `dataset.txt` file and encodes each word at the character level using one-hot encoding, then writes the results to `embeddings.txt`. This is a fundamental data preparation step for natural language processing (NLP) and machine learning applications.

## 📋 Features

- ✅ Character-level one-hot encoding
- ✅ Dynamic padding (all sentences normalized to same size)
- ✅ Automatic unique character set extraction
- ✅ Maximum word length and sentence length calculation
- ✅ Metadata output (embedding dimensions, data statistics)

## 🛠️ Installation

### Requirements
- GCC compiler or any C compiler
- Make (optional, for building)

### Building

**With Make:**
```bash
make
```

**Manual compilation:**
```bash
gcc -o onehot main.c -Wall
```

## 📁 File Structure

```
onehot-encoder-c/
├── src/
│   └── main.c          # Main program file
├── dataset/
│   └── dataset.txt     # Input data file
├── README.md           # This file
└── Makefile           # Build file
```

## 🚀 Usage

### 1. Create Dataset

First, create a `dataset.txt` file. Format:

```
Q:Hello how are you
A:I am fine thanks
---
Q:What is the weather today
A:Sunny and warm
---
```

**Important:** 
- Each question must start with `Q:`
- Each answer must start with `A:`
- Each pair must be separated by `---`

### 2. Run the Program

```bash
./onehot
```

### 3. Output

The program creates an `embeddings.txt` file containing:

- **Metadata section:** Embedding size, word embedding dimension, total pair count
- **Encoded data:** One-hot encoded vectors for each question-answer pair

## 📊 Example Output

```
Metadata part
#####
Maximum embedding length: 2560
Dimension of word embeddings: 640
Number of question-answer pairs: 5
#####
Question: 0000100001...
Answer: 0001000010...
---
```

## 🔧 Makefile Commands

```bash
make          # Build the project
make clean    # Clean compiled files
make run      # Build and run the program
make rebuild  # Clean and rebuild
```

## 📝 Algorithm Description

1. **Data Reading:** Question-answer pairs are read from `dataset.txt`
2. **Preprocessing:** 
   - Find maximum word length
   - Find maximum word count
   - Extract unique characters
3. **Tokenization:** Each sentence is split into words
4. **One-Hot Encoding:** Each word is encoded at character level
5. **Padding:** Short sentences are padded
6. **Output:** Encoded data is written to file

## 🤝 Contributing

1. Fork this repository
2. Create a feature branch (`git checkout -b feature/newFeature`)
3. Commit your changes (`git commit -m 'Add new feature'`)
4. Push to the branch (`git push origin feature/newFeature`)
5. Create a Pull Request

## 📄 License

This project is licensed under the MIT License.

## 👤 Developer

Feel free to open issues for any questions.

## 🔍 Notes

- Program can process maximum 200 question-answer pairs
- Maximum sentence length is 1024 characters
- Maximum word length is 256 characters
- Only ASCII characters (32-126) are supported
