# OnePointCTF

[简体中文](README.md) · **English overview** · [Sample exercise](course/ch16/README.md)

Work through one idea at a time in **24 short exercises** on how Linux and Windows programs represent data. Read the question on GitHub, try an answer, then open the hint or the worked solution. The lessons, notes and terminal prompts are in Simplified Chinese.

## How much space do eight pixels take?

A drawing program stores eight pixels. Each pixel has a red, a green and a blue channel. Each channel uses a 16-bit unsigned integer. There is no padding, and one byte is eight bits. How many bytes does the pixel data take?

Give your answer as a decimal integer without units. [Open the original question and solution](course/ch16/README.md).

<details>
<summary>Show a hint in English</summary>

Start with the number of bytes per channel. How many channels make up a pixel?

</details>

## Check an answer offline

Download the repository and run this command from its root directory with Python 3.8 or later. The checker uses only the standard library.

```sh
python play.py ch16
```

Use `python3` if needed. At the `提交 >` prompt, enter your answer, type `?` for a hint or `q` to quit. Run `python play.py` without an exercise ID to list the exercises.

![Typeset transcript of exercise 16 showing the hint after a question mark is entered](docs/pixels.gif)

[Static transcript](docs/pixels.png) · [All 24 exercises](README.md) · [Study notes](notes/README.md)

If a question seems unclear, [open an issue](https://github.com/haunted-pickle-orbit/OnePointCTF/issues) with its exercise ID and the part that was confusing.
