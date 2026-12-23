/* 1上げるのに必要な食数の表を作るシミュレータ (Elin stable 23.362.1 の食事処理を再現)
 *
 * 主能力 L を固定して食べ続け、1上昇あたりの平均食数を求める。
 *   X = 食事係数 × 同行補正の倍率 × 主能力経験値の特性値
 *   Y = 食事係数 × 潜在の特性値
 * 出力: 主能力ごとに1行、X/(L+4) が48段階 × Y が44段階(どちらも対数刻み)
 *
 * 段階や範囲を変えたら、build.py と page.html の定数も合わせること。
 */
#include <stdio.h>
#include <stdint.h>
#include <math.h>

static uint64_t st = 88172645463325252ULL;
static inline uint64_t r64(void) { st ^= st << 13; st ^= st >> 7; st ^= st << 17; return st; }
static inline int rnd(int m) { return m > 0 ? (int)((r64() >> 33) % m) : 0; }
static inline double rf(void) { return (r64() >> 11) * (1.0 / 9007199254740992.0); }

static double meals(int L, double X, double Y) {
    double e = X * 8 / 3;               /* 1食の経験値(補正前) */
    double den = 100 + 25.0 * L;        /* 主能力が高いほど上がりにくい */
    double best = den * 1000 / (e * 1000);
    if (best < 1) best = 1;
    int K = (int)(1.5e5 / best);        /* 計測する上昇回数 */
    if (K < 40) K = 40;
    if (K > 1500) K = 1500;
    const int W = 15;                   /* 捨てる助走の上昇回数 */
    int h = ((int)(Y / 5) + 1) / 2;
    int T = 300, ex = 0, lv = 0;        /* 一時潜在、経験値、上昇回数 */
    long n = 0;
    while (lv < K + W) {
        if (lv >= W) n++;
        int P = 80 + T;                 /* 潜在は基礎80、合計1000で頭打ち */
        if (P > 1000) P = 1000;
        double a = e * P / den;
        int ia = (int)a;
        if (rf() < a - ia) ia++;
        ex += ia;
        if (ex >= 1000) {               /* 1食で上がるのは1まで。余りは半分、最大500を持ち越す */
            int o = (ex - 1000) / 2;
            ex = o > 500 ? 500 : o;
            T -= T / 4 + rnd(5) + 5;
            if (T < 0) T = 0;
            lv++;
        }
        int d = T * 2 / 3;              /* 一時潜在が高いほど増えにくい */
        if (d < 100) d = 100;
        T += (h + rnd(h)) * 100 / d;
        if (T > 1000) T = 1000;
    }
    return (double)n / K;
}

int main(void) {
    const int Ls[] = {100, 300, 500, 1000, 2000, 3000, 5000, 7000, 10000};
    for (int l = 0; l < 9; l++) {
        for (int i = 0; i < 48; i++) {
            double u = 0.002 * pow(120 / 0.002, i / 47.0);
            for (int j = 0; j < 44; j++) {
                double Y = 4 * pow(60000 / 4.0, j / 43.0);
                printf("%.5f ", meals(Ls[l], u * (Ls[l] + 4), Y));
            }
        }
        printf("\n");
    }
}
