import asyncio
from collections.abc import AsyncIterator


async def ticks() -> AsyncIterator[int]:
    for i in range(1, 4):
        await asyncio.sleep(0)
        yield i


async def main() -> None:
    async for value in ticks():
        print(f"tick={value}")


if __name__ == "__main__":
    asyncio.run(main())
