import { PUBLIC_CLOCK_URL } from "$env/static/public";
export async function sendClockBuffer(buffer: ArrayBuffer) {
    const res = await fetch(`${PUBLIC_CLOCK_URL}/update`, {
        method: "POST",
        body: buffer
    });
    return res;
}