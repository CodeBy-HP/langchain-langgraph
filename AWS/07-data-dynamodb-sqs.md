# 07 - Data and Messaging: DynamoDB and SQS

## DynamoDB

DynamoDB is a fully managed NoSQL key-value and document database. It is designed for low-latency access at scale.

## DynamoDB Concepts

- Table: collection of items.
- Item: row-like record.
- Attribute: field in an item.
- Partition key: determines data partition.
- Sort key: optional second key for ordering and range queries.
- Primary key: partition key alone or partition key plus sort key.
- GSI: global secondary index with different key structure.
- LSI: local secondary index with same partition key and different sort key.
- Streams: ordered change records for table items.
- TTL: automatically expires items.

## Capacity Modes

- On-demand: pay per request, good for unpredictable traffic.
- Provisioned: specify read/write capacity, good for predictable traffic and cost control.

## DynamoDB Design Principle

Start from access patterns. In DynamoDB, you design keys and indexes based on queries you need. Avoid thinking like SQL joins.

Example:

- Access pattern: get all orders for a user sorted by date.
- Partition key: `USER#123`
- Sort key: `ORDER#2026-06-28T10:00:00`

## Hot Partition

A hot partition happens when too much traffic goes to one partition key. Fix with better key distribution, write sharding, caching, or redesigned access pattern.

## SQS

SQS is a managed message queue used to decouple producers and consumers.

## SQS Queue Types

Standard queue:

- Very high throughput.
- At-least-once delivery.
- Best-effort ordering.

FIFO queue:

- First-in-first-out ordering.
- Exactly-once processing support when using deduplication correctly.
- Message group ID controls ordered groups.

## SQS Concepts

- Visibility timeout: time during which a received message is hidden from other consumers.
- Dead-letter queue: stores messages that repeatedly fail processing.
- Long polling: waits for messages, reduces empty responses and cost.
- Delay queue/message timer: makes messages available later.
- Retention period: how long messages stay if not deleted.

## Lambda with SQS

Lambda can poll SQS. If processing succeeds, Lambda deletes messages. If processing fails, messages become visible again after visibility timeout and may eventually go to DLQ.

## SQS vs SNS vs EventBridge

- SQS: queue; one consumer group pulls work.
- SNS: pub/sub fanout; pushes messages to subscribers.
- EventBridge: event bus with routing rules, SaaS/AWS event integration, event-driven architecture.

## Cross Questions

Q: Why are duplicate SQS messages processed?
A: Standard SQS is at-least-once. Consumers must be idempotent.

Q: How to avoid losing failed messages?
A: Configure DLQ, retries, alarms on DLQ depth, idempotent processing, and proper visibility timeout.

Q: DynamoDB query is slow or expensive. Why?
A: Bad key design, scan instead of query, missing index, hot partition, large items, or over-fetching.

Official references:

- https://docs.aws.amazon.com/amazondynamodb/latest/developerguide/Introduction.html
- https://docs.aws.amazon.com/amazondynamodb/latest/developerguide/bp-general-nosql-design.html
- https://docs.aws.amazon.com/AWSSimpleQueueService/latest/SQSDeveloperGuide/welcome.html
