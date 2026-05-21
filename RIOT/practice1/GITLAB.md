# GitLab submission (MIEM)

Push this tree to your fork on [https://git.miem.hse.ru](https://git.miem.hse.ru) (course requirement).

```bash
cd hardware-iot-cps/RIOT
git remote add miem git@git.miem.hse.ru:<username>/riot.git   # if not added
git checkout -b practice1-min10
git add practice1/
git commit -m "Practice 1: tasks 1,8,9,14,18,19"
git push -u miem practice1-min10
```

Build on Linux or WSL (RIOT `make` expects Unix paths and `pwd`).

Demo order: see [README.md](README.md) checklist.