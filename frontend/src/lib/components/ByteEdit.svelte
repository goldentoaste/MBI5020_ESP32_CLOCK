<script lang="ts">
    interface Props {
        data: number; // assume 8 bits
    }

    let { data = $bindable(0) }: Props = $props();
    let bits = $derived.by(() => {
        let arr = [];
        for (let i = 0; i < 8; i++) {
            arr.push(((data >> i) & 1) === 1);
        }
        return arr;
    });
</script>

<div class="container">
    <div class="row">
        {#each bits as bit, index}
            <input
                class="bit"
                type="checkbox"
                checked={bits[index]}
                onchange={() => {
                    data = data ^ (1 << index);
                }}
            />
        {/each}
    </div>
</div>

<style>
    .container {
        display: flex;
        justify-content: center;
        align-items: center;

        padding: 1rem;
        border: 1px solid black;

        width: fit-content;
    }

    .row {
        display: flex;
        flex-direction: row-reverse;
        gap: 0.5rem;
        justify-content: center;
    }

    .bit {
        appearance: none;

        border: 1px solid black;
        display: inline-flex;
        padding: 0.25rem;
        min-width: 1rem;
        min-height: 1rem;

        align-items: center;
        justify-content: center;

        cursor: pointer;
    }

    .bit::after {
        content: "0";
    }

    .bit:checked::after {
        content: "1";
    }
</style>
