import os
import sys


def create_random_bin(filename: str, size_bytes: int) -> None:
    chunk_size = 1024 * 1024  # 1 МБ за один проход
    with open(filename, "wb") as f:
        remaining = size_bytes
        while remaining > 0:
            current_chunk = min(chunk_size, remaining)
            f.write(os.urandom(current_chunk))
            remaining -= current_chunk


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print(f"Использование: python {sys.argv[0]} <размер_в_байтах> [имя_файла]")
        sys.exit(1)

    size = int(sys.argv[1])
    output_file = sys.argv[2] if len(sys.argv) > 2 else "random.bin"

    create_random_bin(output_file, size)
    print(f"Создан файл '{output_file}' размером {size} байт.")
