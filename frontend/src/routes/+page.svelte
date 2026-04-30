<script lang="ts">
    import { sendClockBuffer } from "$lib/api/clock";
    import ByteEdit from "$lib/components/ByteEdit.svelte";
    import { createDelayedCall } from "$lib/utils";
    import { tick } from "svelte";

    let digits = $state([0, 0, 0, 0, 0, 0]);
    let logs: string[] = $state([]);

    let updateClock = createDelayedCall(() => {
        let bytes = new Uint8Array(digits);
        let buffer = bytes.buffer;

        logs.push(
            `Sending buffer: ${Array.from(bytes)
                .map((b) => b.toString(16).padStart(2, "0"))
                .join(" ")}`,
        );
        sendClockBuffer(buffer)
            .then(async (res) => {
                logs.push(`Buffer sent successfully, res: ${await res.text()}`);
            })
            .catch((err) => {
                logs.push(`Error sending buffer: ${err}`);
            });
    }, 1000);

    let initial = $state(true);

    $effect(() => {
        if (initial) {
            initial = false;
            return;
        }

        [...digits];
        updateClock();
    });

    let logContainer = $state<HTMLDivElement>();
    $effect(() => {
        [...logs];
        setTimeout(() => {
            logContainer?.scrollTo(0, -logContainer.scrollHeight);
        }, 0);
    });
</script>

<h1>Clock Tester</h1>

<div class="container">
    {#each digits as digit, index}
        <div class="byteItem">
            <span>{index + 1}.</span>
            <ByteEdit bind:data={digits[index]} />
        </div>
    {/each}
</div>

<div class="log" bind:this={logContainer}>
    {#each logs as log}
        <div class="logItem">{log}</div>
    {/each}
    <h2>Logs</h2>
</div>

<style>
    .log > h2 {
        position: sticky;
        top: 0;
        background: white;
    }
    .log {
        width: 250px;
        border: 1px solid black;

        max-height: 400px;
        overflow-y: auto;

        padding: 1rem;
        margin: 1rem;

        display: flex;
        flex-direction: column-reverse;
    }

    .logItem {
        padding: 0.25rem;
        border-top: 1px solid #ccc;
    }
    .logItem:last-child {
        border-top: none;
    }

    .container {
        display: flex;
        flex-direction: column;
        gap: 1rem;
    }
    .byteItem {
        display: flex;
        align-items: center;
        gap: 0.5rem;
    }
</style>
