#include <stdio.h>
#include <string.h>
#include "moves.h"
#include "apply_moves.h"
#include "solve_yellow_corners_orient.h"

static int is_solved(char c[6][3][3]) {
    char colors[] = {'W','R','G','O','B','Y'};
    for (int f = 0; f < 6; f++)
        for (int r = 0; r < 3; r++)
            for (int k = 0; k < 3; k++)
                if (c[f][r][k] != colors[f]) return 0;
    return 1;
}

static int dfr_moves_needed(char c[6][3][3]) {
    if (c[5][0][2] == 'Y') return 0;   // Zaten yönlendirilmiş (Sarı aşağıda)
    if (c[1][2][0] == 'Y') return 2;   // Sarı sağda ise 2 kez (R U R' U') yeterli
    if (c[2][2][2] == 'Y') return 4;   // Sarı önde ise 4 kez (R U R' U') gerekli
    return -1;
}

void solve_yellow_corners_orient(char cube[6][3][3]) {
    printf("\n=== STEP 7: YELLOW CORNERS ORIENT ===\n");

    if (is_solved(cube)) {
        printf("  Already solved!\n");
        printf("\n=== CUBE SOLVED! ===\n\n");
        return;
    }

    // Alt (D) katmandaki köşeyi yerinde döndürmek için kullanılması gereken doğru algoritma
    const char* rot = "R U R' U'";

    for (int corner = 0; corner < 4; corner++) {
        int needed = dfr_moves_needed(cube);

        if (needed == -1) {
            printf("  HATA: Corner %d DFR'de sari yok!\n", corner);
            return;
        }

        printf("  Corner %d: %d hamle\n", corner, needed);

        // R U R' U' x needed uygula
        for (int i = 0; i < needed; i++) {
            apply_moves(cube, rot);
        }

        /*
         * KRİTİK NOKTA:
         * R U R' U' algoritması DFR köşesini kendi yerinde döndürürken,
         * üst (U) katmanı geçici olarak bozar. Ancak tüm köşeler bittiğinde
         * toplam hamle 6'nın katı olacağı için üst katman sihirli şekilde eski
         * haline (çözülmüş durumuna) geri döner.
         *
         * Bu yüzden hiçbir "telafi" (D') yapmamıza gerek yoktur.
         * Sadece bir sonraki bozuk köşeyi DFR noktasına getirmek için 1 kez D yapıyoruz.
         */
        if (corner < 3) {
            apply_moves(cube, "D");
            printf("  Sonraki koseye gecis: D\n");
        }
    }

    // Son hizalama: Köşeler yerlerine gelene kadar D katmanını döndür
    printf("  Son hizalama...\n");
    for (int d = 0; d < 4; d++) {
        if (is_solved(cube)) break;
        apply_moves(cube, "D");
    }

    if (is_solved(cube))
        printf("\n=== CUBE SOLVED! ===\n\n");
    else
        printf("\n=== ORIENT FAILED ===\n\n");
}