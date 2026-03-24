import pygame
import sys
import random

# Inicialização do pygame
pygame.init()

# Configurações da tela
WIDTH, HEIGHT = 600, 400
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Jogo da Forca")

# Cores
WHITE = (255, 255, 255)
BLACK = (0, 0, 0)
RED = (255, 0, 0)

# Fonte
FONT = pygame.font.SysFont('arial', 30)
FONT_SMALL = pygame.font.SysFont('arial', 20)

# Palavras para o jogo
words = ["PYTHON", "FORCA", "PROGRAMACAO", "CADEIA", "CARACTER", "ALGORITMO"]

# Função para desenhar o texto centralizado
def draw_text_center(text, font, color, surface, y):
textobj = font.render(text, True, color)
textrect = textobj.get_rect(center=(WIDTH//2, y))
surface.blit(textobj, textrect)

# Função para desenhar a palavra com letras descobertas
def draw_word(word, guessed_letters):
display_word = ""
for letter in word:
if letter in guessed_letters:
display_word += letter + " "
else:
display_word += "_ "
draw_text_center(display_word.strip(), FONT, BLACK, screen, HEIGHT//2)

# Função para desenhar as letras erradas
def draw_wrong_letters(wrong_letters):
text = "Letras erradas: " + " ".join(wrong_letters)
draw_text_center(text, FONT_SMALL, RED, screen, HEIGHT//2 + 50)

# Função principal do jogo
def main():
word = random.choice(words)
guessed_letters = []
wrong_letters = []
attempts = 6
run = True

while run:
screen.fill(WHITE)

for event in pygame.event.get():
if event.type == pygame.QUIT:
run = False
pygame.quit()
sys.exit()
if event.type == pygame.KEYDOWN:
letter = event.unicode.upper()
if letter.isalpha() and letter not in guessed_letters and letter not in wrong_letters:
if letter in word:
guessed_letters.append(letter)
else:
wrong_letters.append(letter)
attempts -= 1

# Mostrar palavra com letras adivinhadas
draw_word(word, guessed_letters)
# Mostrar letras erradas
draw_wrong_letters(wrong_letters)
# Mostrar tentativas restantes
draw_text_center(f"Tentativas restantes: {attempts}", FONT_SMALL, BLACK, screen, 30)

# Verificar vitória
won = all(letter in guessed_letters for letter in word)
if won:
draw_text_center("Parabéns! Você ganhou!", FONT, (0, 150, 0), screen, HEIGHT - 50)
pygame.display.update()
pygame.time.delay(3000)
run = False

# Verificar derrota
if attempts <= 0:
draw_text_center(f"Fim de jogo! Palavra: {word}", FONT, RED, screen, HEIGHT - 50)
pygame.display.update()
pygame.time.delay(3000)
run = False

pygame.display.update()

pygame.quit()

if __name__ == "__main__":
main()
