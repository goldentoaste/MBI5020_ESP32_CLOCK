import { PUBLIC_CLOCK_URL } from "$env/static/public";
export async function sendClockBuffer(buffer: number[]) {
    const res = await fetch(`${PUBLIC_CLOCK_URL}/update`, {
        method: "POST",
        headers: {
            'Content-Type': 'application/plain'
        },
        body: buffer.join(",")
    });
    return res;
}